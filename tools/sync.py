"""
sync.py - saves competitive programming work to GitHub, one commit per problem.

    python tools/sync.py              normal run (what "SYNC NOW.bat" does)
    python tools/sync.py --auto       silent run (what the scheduled task does)
    python tools/sync.py --dry-run    shows what it would do and changes nothing
    python tools/sync.py --no-push    commits, but does not upload

What it does, in order:
  1. Asks the public Codeforces API for accepted problems and contest status.
  2. Finds the solutions that are new or changed.
  3. HOLDS BACK anything that may belong to a contest still running, so a
     solution is never published during a round.
  4. Commits each solution separately, dated when the file was last saved.
  5. Rebuilds the progress table in README.md.
  6. Pushes to GitHub.

Only the Python standard library is used.
"""
import argparse
import base64
import hashlib
import json
import os
import random
import re
import shutil
import ssl
import string
import subprocess
import sys
import time
import urllib.error
import urllib.parse
import urllib.request
from datetime import datetime
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOOLS = ROOT / "tools"
CONFIG = json.loads((TOOLS / "config.json").read_text(encoding="utf-8"))
CACHE_FILE = TOOLS / "codeforces_cache.json"
KEY_FILE = TOOLS / "codeforces_key.txt"
LOG_FILE = TOOLS / "sync.log"
WARNING_FILE = ROOT / "WARNING - sync failed.txt"

HANDLE = CONFIG["codeforces_handle"]
HOLD_SECONDS = CONFIG["hold_hours"] * 3600
CODE = {".cpp", ".cc", ".py", ".java"}
# Judges with no live contests: safe to upload right away.
PRACTICE_JUDGES = {"CSES", "EDU", "Kattis", "LeetCode", "SPOJ", "Talleres", "Timus", "USACO", "UVa"}
NOT_JUDGES = {"tools", "templates"}

lines = []


def say(text=""):
    lines.append(text)
    try:
        print(text)
    except (UnicodeEncodeError, AttributeError, OSError):
        pass  # no console (scheduled run) or a console without that character


# ------------------------------------------------------------------ git
def git(*args, env=None, check=True):
    full_env = dict(os.environ, **(env or {}))
    flags = getattr(subprocess, "CREATE_NO_WINDOW", 0)
    r = subprocess.run(["git", "-c", "core.quotepath=false", *args], cwd=ROOT, env=full_env,
                       capture_output=True, text=True, encoding="utf-8", errors="replace",
                       creationflags=flags)
    if check and r.returncode != 0:
        raise RuntimeError(f"git {' '.join(args[:2])} failed: {(r.stderr or r.stdout).strip()}")
    return r


def changed_files():
    """[(status, relative path)] with status 'new', 'changed' or 'deleted'."""
    out = git("status", "--porcelain", "-z", "-uall", "--no-renames").stdout
    result = []
    for entry in out.split("\0"):
        if len(entry) < 4:
            continue
        code, path = entry[:2], entry[3:]
        kind = "new" if "?" in code or "A" in code else "deleted" if "D" in code else "changed"
        result.append((kind, path))
    return result


# ----------------------------------------------------------- Codeforces
def fetch_with_windows(url, reason):
    """Some Python installs lack the certificates to verify Codeforces. Windows' own
    curl uses the Windows certificate store. The certificate is still verified."""
    curl = Path(os.environ.get("SystemRoot", r"C:\Windows")) / "System32" / "curl.exe"
    if not curl.exists():
        raise reason
    # The address goes through stdin, so the signed request is not visible in the process list.
    r = subprocess.run([str(curl), "--silent", "--show-error", "--fail", "--max-time", "60",
                        "--user-agent", "icpc-practice-sync", "--config", "-"],
                       input=f'url = "{url}"\n'.encode(), capture_output=True,
                       creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    if r.returncode != 0:
        raise RuntimeError("Windows could not connect either: " + r.stderr.decode("utf-8", "replace").strip())
    return json.loads(r.stdout.decode("utf-8"))


def api(method, **params):
    url = f"https://codeforces.com/api/{method}?{urllib.parse.urlencode(params)}"
    req = urllib.request.Request(url, headers={"User-Agent": "icpc-practice-sync"})
    try:
        with urllib.request.urlopen(req, timeout=40) as r:
            data = json.load(r)
    except urllib.error.URLError as e:
        if not isinstance(e.reason, ssl.SSLCertVerificationError):
            raise
        data = fetch_with_windows(url, e)
    if data.get("status") != "OK":
        raise RuntimeError(data.get("comment", "Codeforces API error"))
    return data["result"]


def signed(method, key, secret, **params):
    params.update(apiKey=key, time=int(time.time()))
    rand = "".join(random.choices(string.ascii_lowercase + string.digits, k=6))
    query = "&".join(f"{k}={v}" for k, v in sorted((k, str(v)) for k, v in params.items()))
    sig = hashlib.sha512(f"{rand}/{method}?{query}#{secret}".encode()).hexdigest()
    return api(method, **params, apiSig=rand + sig)


def accepted_problems(subs):
    """First accepted submission of each problem."""
    solved = {}
    for s in subs:
        if s.get("verdict") != "OK" or "contestId" not in s["problem"]:
            continue
        p = s["problem"]
        k = f"{p['contestId']}{p['index']}"
        entry = {"contest": p["contestId"], "index": p["index"], "name": p["name"],
                 "rating": p.get("rating", 0), "tags": p.get("tags", []),
                 "time": s["creationTimeSeconds"], "during": s["author"]["participantType"]}
        if k not in solved or entry["time"] < solved[k]["time"]:
            solved[k] = entry
    return solved


def edu_problem(path):
    """(contest, letter) of a Codeforces EDU file, from its link or from config.json."""
    path = Path(path)
    head = (ROOT / path).read_text(encoding="utf-8", errors="replace")[:1500]
    m = re.search(r"/practice/contest/(\d+)/problem/([A-Z]\d?)", head)
    if m:
        return int(m.group(1)), m.group(2)
    for contest, folder in CONFIG.get("edu_contests", {}).items():
        if path.parent.as_posix() == f"EDU/{folder}":
            return int(contest), path.stem
    return None


def load_codeforces():
    """Returns (cache, live). live=False means there was no connection."""
    cache = {"solved": {}, "contests": {}, "unfinished": [], "finished_max": 0}
    if CACHE_FILE.exists():
        cache.update(json.loads(CACHE_FILE.read_text(encoding="utf-8")))
    try:
        subs = api("user.status", handle=HANDLE)
        time.sleep(2.1)  # the API allows one request every two seconds
        contests = api("contest.list", gym="false")
    except Exception as e:
        say(f"Codeforces did not answer ({e}). Using the last saved data.")
        return cache, False
    solved = accepted_problems(subs)
    used = {str(v["contest"]) for v in solved.values()} | {
        p.name for p in (ROOT / "Codeforces").glob("*") if p.is_dir()}
    cache = {
        "solved": solved,
        "contests": {str(c["id"]): c["name"] for c in contests if str(c["id"]) in used},
        "unfinished": [c["id"] for c in contests if c["phase"] != "FINISHED"],
        "finished_max": max((c["id"] for c in contests if c["phase"] == "FINISHED"), default=0),
        "broken": cache.get("broken", []),
    }
    return cache, True


def import_accepted(cache, dry):
    """Optional. Downloads accepted code that is not on this computer yet.
    Needs your own Codeforces API key in tools/codeforces_key.txt (never uploaded)."""
    if not KEY_FILE.exists():
        return
    key_lines = [x.strip() for x in KEY_FILE.read_text(encoding="utf-8-sig").splitlines() if x.strip()]
    if len(key_lines) < 2:
        say("codeforces_key.txt needs two lines: the key and the secret. Import skipped.")
        return
    try:
        time.sleep(2.1)
        subs = signed("user.status", key_lines[0], key_lines[1], handle=HANDLE, includeSources="true")
    except Exception as e:
        say(f"Could not import from Codeforces: {e}")
        return
    # Your key also shows private contests and EDU, which the public list leaves out.
    cache["solved"].update(accepted_problems(subs))
    count = missing_source = 0
    # EDU problems already saved under EDU/ must not be imported again as gym.
    seen = {edu_problem(f.relative_to(ROOT)) for f in (ROOT / "EDU").rglob("*")
            if f.is_file() and f.suffix.lower() in CODE}
    # A solution that was here before and is gone now was deleted on purpose: leave it out.
    known = set(git("log", "--all", "--format=", "--name-only", check=False).stdout.splitlines())
    for s in subs:  # newest first: keeps the latest accepted version
        p = s["problem"]
        if s.get("verdict") != "OK" or "contestId" not in p:
            continue
        cid = p["contestId"]
        if (cid, p["index"]) in seen or cid in cache["unfinished"]:
            continue
        seen.add((cid, p["index"]))
        folder = ROOT / ("Gym" if cid >= 100000 else "Codeforces") / str(cid)
        files = [folder / (p["index"] + e) for e in CODE]
        if any(f.exists() or f.relative_to(ROOT).as_posix() in known for f in files):
            continue
        source = s.get("source")
        if s.get("sourceBase64"):
            source = base64.b64decode(s["sourceBase64"]).decode("utf-8", "replace")
        if not source:
            missing_source += 1
            continue
        lang = s.get("programmingLanguage", "")
        ext = ".py" if "Py" in lang else ".java" if "Java" in lang else ".cpp"
        count += 1
        if dry:
            say(f"  would import {cid}{p['index']} - {p['name']}")
            continue
        folder.mkdir(parents=True, exist_ok=True)
        c = "#" if ext == ".py" else "//"
        kind = "gym" if cid >= 100000 else "contest"
        head = (f"{c} Problem: {p['index']}. {p['name']}\n"
                f"{c} URL: https://codeforces.com/{kind}/{cid}/problem/{p['index']}\n\n")
        target = folder / (p["index"] + ext)
        target.write_text(head + source.replace("\r\n", "\n"), encoding="utf-8")
        os.utime(target, (s["creationTimeSeconds"],) * 2)
    if count:
        say(f"Imported {count} accepted solution(s) from Codeforces.")
    if missing_source:
        say(f"Codeforces did not include the code of {missing_source} submission(s).")


# -------------------------------------------------------------- problems
def is_solution(path):
    parts = Path(path).parts
    return len(parts) >= 2 and parts[0] not in NOT_JUDGES and Path(path).suffix.lower() in CODE


def describe(path, cache):
    """Everything known about the problem in a solution file."""
    p = Path(path)
    judge, stem = p.parts[0], p.stem
    info = {"path": p.as_posix(), "judge": judge, "id": stem, "name": "", "url": "",
            "rating": 0, "tags": [], "accepted": None, "during": "",
            "group": "/".join(p.parts[1:-1]), "time": 0}
    full = ROOT / p
    if full.exists():
        info["time"] = int(min(full.stat().st_mtime, time.time()))
        head = full.read_text(encoding="utf-8", errors="replace")[:1500]
        m = re.search(r"^(?://|#)\s*Problem:\s*(.+?)\s*$", head, re.M)
        if m:
            info["name"] = re.sub(r"^[A-Z]\d{0,2}\s*[.-]\s*", "", m.group(1))
        m = re.search(r"^(?://|#)\s*URL:\s*(\S+)", head, re.M)
        if m:
            info["url"] = m.group(1)
    if judge in ("Codeforces", "Gym") and re.fullmatch(r"[A-Z]\d{0,2}", stem) and len(p.parts) == 3:
        contest = p.parts[1]
        info["id"] = contest + stem
        kind = "gym" if judge == "Gym" else "contest"
        info["url"] = info["url"] or f"https://codeforces.com/{kind}/{contest}/problem/{stem}"
        s = cache["solved"].get(contest + stem)
        info["accepted"] = bool(s)
        if s:
            info.update(name=s["name"], rating=s["rating"], tags=s["tags"], during=s["during"])
    elif judge == "EDU" and full.exists() and edu_problem(p):
        contest, letter = edu_problem(p)
        s = cache["solved"].get(f"{contest}{letter}")
        info["id"] = f"{info['group']}/{stem}"
        if s:
            info.update(name=s["name"], accepted=True)
    elif judge == "CSES" and stem.isdigit():
        info["url"] = info["url"] or f"https://cses.fi/problemset/task/{stem}"
    elif info["group"]:
        info["id"] = f"{info['group']}/{stem}"
    return info


def why_held(path, cache, live, now):
    """Reason not to publish this file yet, or '' if it is safe."""
    parts = Path(path).parts
    full = ROOT / path
    recent = full.exists() and now - full.stat().st_mtime < HOLD_SECONDS
    if parts[0] in PRACTICE_JUDGES:
        return ""
    if parts[0] == "Codeforces" and live and len(parts) > 2 and parts[1].isdigit():
        contest = int(parts[1])
        if contest in cache["unfinished"]:
            return "the contest has not finished"
        if contest <= cache["finished_max"]:
            return ""
    return f"saved less than {CONFIG['hold_hours']} h ago, could be a live contest" if recent else ""


def compiles(path):
    """False only if g++ is available and says the file is broken."""
    if Path(path).suffix.lower() not in (".cpp", ".cc"):
        return True
    gpp = CONFIG["gpp"] if Path(CONFIG["gpp"]).exists() else shutil.which("g++")
    if not gpp:
        return True
    env = dict(os.environ, PATH=str(Path(gpp).parent) + os.pathsep + os.environ.get("PATH", ""))
    try:
        r = subprocess.run([gpp, "-std=c++20", "-fsyntax-only", str(ROOT / path)], env=env,
                           capture_output=True, timeout=90,
                           creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    except (OSError, subprocess.TimeoutExpired):
        return True
    # A broken compiler prints nothing useful; only trust real "error:" lines.
    return r.returncode == 0 or b"error:" not in r.stderr


# ---------------------------------------------------------------- README
def md(text):
    return str(text).replace("|", "\\|")


def build_readme(cache, held, broken):
    solved = list(cache["solved"].values())
    files = []
    for f in sorted(ROOT.rglob("*")):
        rel = f.relative_to(ROOT)
        if ".git" in rel.parts or not f.is_file() or not is_solution(rel) or rel.as_posix() in held:
            continue
        files.append(describe(rel, cache))

    out = ["# Competitive programming", "",
           f"My practice for the ICPC. Codeforces: [{HANDLE}](https://codeforces.com/profile/{HANDLE}).", "",
           "This page is generated by [`tools/sync.py`](tools/sync.py): one commit per problem, "
           "never while its contest is running.", "", "## Progress", "",
           f"- **{len(solved)}** different problems accepted on Codeforces (gym included)",
           f"- **{len(files)}** solutions in this repository", ""]

    ratings = {}
    for s in solved:
        if s["rating"]:
            ratings[s["rating"]] = ratings.get(s["rating"], 0) + 1
    if ratings:
        out += ["| Rating | " + " | ".join(str(r) for r in sorted(ratings)) + " |",
                "|---|" + "---|" * len(ratings),
                "| Solved | " + " | ".join(str(ratings[r]) for r in sorted(ratings)) + " |", ""]

    contests = {}
    for s in solved:
        contests.setdefault(s["contest"], []).append(s)
    rows = []
    for cid, items in contests.items():
        live_solves = [x["index"] for x in items if x["during"] in ("CONTESTANT", "OUT_OF_COMPETITION")]
        virtual = [x["index"] for x in items if x["during"] == "VIRTUAL"]
        if not live_solves and not virtual:
            continue
        after = [x["index"] for x in items if x["during"] == "PRACTICE"]
        kind = "gym" if cid >= 100000 else "contest"
        name = cache["contests"].get(str(cid), f"Gym {cid}" if cid >= 100000 else f"Contest {cid}")
        rows.append((min(x["time"] for x in items),
                     f"| [{md(name)}](https://codeforces.com/{kind}/{cid}) | "
                     f"{'live' if live_solves else 'virtual'} | {' '.join(sorted(live_solves or virtual))} | "
                     f"{' '.join(sorted(after)) or '-'} |"))
    if rows:
        out += ["## Contests", "", "| Contest | Type | Solved during | Solved after |", "|---|---|---|---|"]
        out += [r for _, r in sorted(rows, reverse=True)] + [""]

    out += ["## Solutions", ""]
    for judge in sorted({f["judge"] for f in files}):
        mine = sorted((f for f in files if f["judge"] == judge), key=lambda f: (-f["time"], f["id"]))
        out += [f"### {judge}", "", "| Problem | Code | Rating | Topics | Status |", "|---|---|---|---|---|"]
        for f in mine:
            title = md(f["id"] + (f" - {f['name']}" if f["name"] else ""))
            if f["url"]:
                title = f"[{title}]({f['url']})"
            if f["path"] in broken:
                status = "in progress"
            else:
                status = {True: "accepted", False: "in progress", None: "-"}[f["accepted"]]
            out.append(f"| {title} | [{Path(f['path']).suffix[1:]}]({urllib.parse.quote(f['path'])}) | "
                       f"{f['rating'] or '-'} | {md(', '.join(f['tags'][:3])) or '-'} | {status} |")
        out.append("")
    out += ["## Credits", "",
            "Several snippets in `templates/snippets` come from "
            "[aguajardoc/elinto](https://github.com/aguajardoc/elinto); "
            "see [CREDITS.md](templates/snippets/CREDITS.md).", ""]
    return "\n".join(out)


# ------------------------------------------------------------------ main
def commit_message(kind, info, ok):
    judge = {"Codeforces": "CF"}.get(info["judge"], info["judge"])
    title = f"{judge} {info['id']}" + (f" - {info['name']}" if info["name"] else "")
    if info["rating"]:
        title += f" ({info['rating']})"
    if kind == "deleted":
        return f"Remove {title}"
    if not ok or info["accepted"] is False:
        return f"Work on {title}"
    verb = "Improve" if kind == "changed" else "Solve" if info["accepted"] else "Add"
    return f"{verb} {title}"


def push(auto):
    if git("remote", "get-url", "origin", check=False).returncode != 0:
        say("No GitHub repository connected yet: run SETUP.bat. Your commits are safe on this computer.")
        return True
    env = {"GIT_TERMINAL_PROMPT": "0", "GCM_INTERACTIVE": "never"} if auto else {}
    r = git("push", "-u", "origin", "HEAD", env=env, check=False)
    if r.returncode != 0 and ("fetch first" in r.stderr or "non-fast-forward" in r.stderr):
        p = git("pull", "--rebase", "--autostash", "origin", "main", env=env, check=False)
        if p.returncode != 0:
            git("rebase", "--abort", check=False)
        else:
            r = git("push", "-u", "origin", "HEAD", env=env, check=False)
    if r.returncode != 0:
        say("Upload to GitHub FAILED. Your commits are safe on this computer. Git said:")
        say("  " + r.stderr.strip().replace("\n", "\n  "))
        return False
    say("Uploaded to GitHub.")
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--auto", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--no-push", action="store_true")
    a = ap.parse_args()
    now = time.time()
    say(f"== {datetime.now():%Y-%m-%d %H:%M} ({'automatic' if a.auto else 'manual'})")

    cache, live = load_codeforces()
    if live:
        import_accepted(cache, a.dry_run)

    todo, held, other = [], {}, []
    for kind, path in changed_files():
        if path == "README.md":
            continue
        if not is_solution(path):
            other.append(path)
            continue
        reason = why_held(path, cache, live, now)
        if reason:
            held[path] = reason
        else:
            todo.append((kind, path, describe(path, cache)))
    todo.sort(key=lambda t: t[2]["time"])

    for path, reason in held.items():
        say(f"  held back  {path}  ({reason})")

    broken = {p for p in cache.get("broken", []) if (ROOT / p).exists()}
    for kind, path, info in todo:
        if kind != "deleted":
            (broken.discard if compiles(path) else broken.add)(path)
    cache["broken"] = sorted(broken)

    if a.dry_run:
        for kind, path, info in todo:
            say(f"  would commit: {commit_message(kind, info, path not in broken)}")
        if other:
            say(f"  would commit {len(other)} other file(s)")
        return 0

    if live or not CACHE_FILE.exists() or todo:
        CACHE_FILE.write_text(json.dumps(cache, indent=1, sort_keys=True), encoding="utf-8")

    if other:
        git("add", "-A", "--", *other)
        if git("diff", "--cached", "--quiet", check=False).returncode:
            git("commit", "-q", "-m", "Update templates and tools")
            say(f"  saved {len(other)} other file(s)")

    readme = ROOT / "README.md"
    tracked = set(git("ls-files", "-z").stdout.split("\0"))
    text = build_readme(cache, {p for p in held if p not in tracked}, broken)
    if not readme.exists() or readme.read_text(encoding="utf-8") != text:
        readme.write_text(text, encoding="utf-8")

    for i, (kind, path, info) in enumerate(todo):
        git("add", "-A", "--", path)
        if i == len(todo) - 1:
            git("add", "--", "README.md")  # README travels with the last problem: no filler commits
        if git("diff", "--cached", "--quiet", check=False).returncode == 0:
            continue
        env = {"GIT_AUTHOR_DATE": f"{info['time']} {time.strftime('%z')}"} if info["time"] else {}
        msg = commit_message(kind, info, path not in broken)
        git("commit", "-q", "-m", msg, *(["-m", info["url"]] if info["url"] else []), env=env)
        say(f"  {msg}")
    if git("status", "--porcelain", "--", "README.md").stdout.strip():
        git("add", "--", "README.md")
        git("commit", "-q", "-m", "Update progress")
        say("  progress table updated")
    if not todo and not other:
        say("Nothing new to save.")

    ok = True if a.no_push else push(a.auto)

    week = [f for f in (describe(p.relative_to(ROOT), cache) for p in ROOT.rglob("*")
                        if p.is_file() and ".git" not in p.relative_to(ROOT).parts
                        and is_solution(p.relative_to(ROOT)))
            if now - f["time"] < 7 * 86400 and f["judge"] not in ("Codeforces", "Gym", "Talleres")]
    if week:
        say()
        say("Not Codeforces, last 7 days (log them on your team page if you solved them):")
        for f in sorted(week, key=lambda f: -f["time"]):
            say(f"  {datetime.fromtimestamp(f['time']):%a %d %b}  {f['judge']} {f['id']} {f['name']}  {f['url']}")
    return 0 if ok else 1


if __name__ == "__main__":
    try:
        code = main()
    except Exception as e:
        say(f"ERROR: {e}")
        code = 1
    if "--dry-run" not in sys.argv:
        try:
            old = LOG_FILE.read_text(encoding="utf-8").splitlines()[-400:] if LOG_FILE.exists() else []
            LOG_FILE.write_text("\n".join(old + lines) + "\n", encoding="utf-8")
            if code:
                WARNING_FILE.write_text(
                    "The last automatic save did not reach GitHub.\n"
                    "Double-click SYNC NOW.bat to try again and see the reason.\n\n"
                    + "\n".join(lines) + "\n", encoding="utf-8")
            elif WARNING_FILE.exists():
                WARNING_FILE.unlink()
        except OSError:
            pass
    sys.exit(code)
