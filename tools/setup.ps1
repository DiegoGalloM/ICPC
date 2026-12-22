# One-time setup for the ICPC practice environment (Windows).
# Safe to run again: every step checks first and only does what is missing.
#   -Check   only reports the state of each step, changes nothing
param([switch]$Check)

$ErrorActionPreference = 'Stop'
$root   = Split-Path -Parent $PSScriptRoot
$config = Get-Content (Join-Path $PSScriptRoot 'config.json') -Raw | ConvertFrom-Json
$repo   = $config.github_repo
$gppDir = Split-Path -Parent $config.gpp
$task   = 'ICPC practice sync'
$issues = @()

function Title($t) { Write-Host ''; Write-Host "== $t" -ForegroundColor Cyan }
function Ok($t)    { Write-Host "   OK      $t" -ForegroundColor Green }
function Info($t)  { Write-Host "           $t" }
function Bad($t)   { Write-Host "   MISSING $t" -ForegroundColor Yellow; $script:issues += $t }
function Ask($q)   { (Read-Host "   $q [Y/n]") -notmatch '^\s*n' }

function Find-CPEditor {
    $keys = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\*',
            'HKLM:\Software\Microsoft\Windows\CurrentVersion\Uninstall\*',
            'HKLM:\Software\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\*'
    foreach ($e in Get-ItemProperty $keys -ErrorAction SilentlyContinue) {
        if ($e.PSObject.Properties['DisplayName'] -and $e.DisplayName -match '^(CP Editor|cpeditor)' -and
            $e.PSObject.Properties['InstallLocation'] -and $e.InstallLocation) {
            $exe = Join-Path $e.InstallLocation 'cpeditor.exe'
            if (Test-Path $exe) { return $exe }
        }
    }
    return $null
}

function Find-Python {
    foreach ($name in 'python', 'py') {
        foreach ($c in @(Get-Command $name -All -CommandType Application -ErrorAction SilentlyContinue)) {
            if ($c.Source -like '*WindowsApps*') { continue }   # Microsoft Store placeholder
            try { $exe = & $c.Source -c 'import sys; print(sys.executable)' 2>$null } catch { continue }
            if ($exe -and (Test-Path $exe)) { return $exe }
        }
    }
    foreach ($exe in 'C:\Python314\python.exe', 'C:\Python313\python.exe') { if (Test-Path $exe) { return $exe } }
    return $null
}

# ---------------------------------------------------------------- 1
Title '1/6  Compiler'
if (-not (Test-Path $config.gpp)) {
    Bad "g++ is not at $($config.gpp). Open 'MSYS2 UCRT64' and run: pacman -S mingw-w64-ucrt-x86_64-gcc"
} else {
    $winDir = $gppDir -replace '/', '\'
    # Read PATH without expanding variables such as %USERPROFILE%, so nothing in it changes.
    $key  = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey('Environment', $false)
    $user = [string]$key.GetValue('Path', '', 'DoNotExpandEnvironmentNames')
    $key.Close()
    $all  = (($user + ';' + [Environment]::GetEnvironmentVariable('Path', 'Machine')) -split ';') |
            ForEach-Object { $_.Trim().TrimEnd('\') }
    if ($all -contains $winDir) {
        Ok "$winDir is in PATH"
    } elseif ($Check) {
        Bad "$winDir is not in PATH"
    } elseif (Ask "Add $winDir to your user PATH? CP Editor needs it to compile") {
        $key = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey('Environment', $true)
        $key.SetValue('Path', ($user.TrimEnd(';') + ';' + $winDir).TrimStart(';'), 'ExpandString')
        $key.Close()
        # Setting and clearing a dummy variable tells Windows that the environment changed.
        [Environment]::SetEnvironmentVariable('ICPC_SETUP', '1', 'User')
        [Environment]::SetEnvironmentVariable('ICPC_SETUP', $null, 'User')
        Ok 'Added to PATH'
    } else { Bad 'compiler folder not in PATH' }
    $env:Path = "$winDir;$env:Path"

    $exe = Join-Path ([IO.Path]::GetTempPath()) 'icpc_setup_test.exe'
    $flags = '-std=c++20 -O2 -static -D_GLIBCXX_ASSERTIONS -fsanitize=undefined -fsanitize-undefined-trap-on-error' -split ' '
    $ErrorActionPreference = 'Continue'
    & $config.gpp @flags (Join-Path $root 'templates\template.cpp') -o $exe 2>&1 | Out-String | Set-Variable log
    $built = $LASTEXITCODE -eq 0
    $ErrorActionPreference = 'Stop'
    if ($built) { Ok 'the template compiles'; Remove-Item $exe -ErrorAction SilentlyContinue }
    else { Bad 'the template did not compile. The compiler said:'; Write-Host $log }
}

# ---------------------------------------------------------------- 2
Title '2/6  CP Editor'
$editor = Find-CPEditor
if (-not $editor -and -not $Check -and (Ask 'Install CP Editor with winget?')) {
    $ErrorActionPreference = 'Continue'
    winget install --id CPEditor.CPEditor -e --accept-source-agreements --accept-package-agreements
    $ErrorActionPreference = 'Stop'
    $editor = Find-CPEditor
}
if ($editor) { Ok $editor } else { Bad 'CP Editor. Manual download: https://cpeditor.org/download/ , then run SETUP again' }

# ---------------------------------------------------------------- 3
Title '3/6  CP Editor settings'
$cfgDir = Join-Path $env:LOCALAPPDATA 'cpeditor'
$cfg    = Join-Path $cfgDir 'settings.ini'
$mine   = Join-Path $PSScriptRoot 'cpeditor-settings.cpeditor'
$loaded = (Test-Path $cfg) -and ((Get-Content $cfg -Raw) -match [regex]::Escape('Dev/ICPC/templates/template.cpp'))
if ($loaded) {
    Ok 'already loaded (your later changes are kept)'
} elseif ($Check) {
    Bad 'settings not loaded yet'
} else {
    while (Get-Process cpeditor -ErrorAction SilentlyContinue) {
        Read-Host '   CP Editor is open and would overwrite them. Close it, then press Enter' | Out-Null
    }
    New-Item -ItemType Directory -Force $cfgDir | Out-Null
    if (Test-Path $cfg) {
        $bak = "$cfg.backup-$(Get-Date -Format yyyyMMdd-HHmmss)"
        Copy-Item $cfg $bak
        Info "Your previous settings were kept in $bak"
    }
    Copy-Item $mine $cfg -Force
    Ok 'settings, shortcuts and snippets loaded'
}

# ---------------------------------------------------------------- 4
Title '4/6  GitHub'
Push-Location $root
try {
    $ErrorActionPreference = 'Continue'
    if ((git status 2>&1 | Out-String) -match 'dubious ownership') {
        Info 'Git does not recognise you as the owner of this folder yet.'
        if (-not $Check -and (Ask "Tell git to trust $root ? Only this folder")) {
            git config --global --add safe.directory ($root -replace '\\', '/')
        } else { Bad 'git does not trust this folder yet' }
    }
    $origin = git remote get-url origin 2>$null
    if ($origin) {
        Ok "connected to $origin"
    } elseif ($Check) {
        Bad 'no GitHub repository connected'
    } else {
        $name = ($repo -split '/')[1]
        Info "I will open GitHub with the form filled in. Check the name ($name) and that it is Public,"
        Info 'do NOT add a README, and press the green Create repository button.'
        Read-Host '   Press Enter to open it' | Out-Null
        Start-Process "https://github.com/new?name=$name&visibility=public&description=Competitive+programming+practice+for+the+ICPC"
        if (Ask 'Is the repository created?') {
            git remote add origin "https://github.com/$repo.git"
            git push -u origin main
            if ($LASTEXITCODE -eq 0) { Ok "uploaded: https://github.com/$repo" }
            else { git remote remove origin; Bad 'the upload failed (see the message above). Run SETUP again' }
        } else { Bad 'GitHub repository not created yet' }
    }
} finally { $ErrorActionPreference = 'Stop'; Pop-Location }

# ---------------------------------------------------------------- 5
Title '5/6  Automatic saving'
$python = Find-Python
if (-not $python) {
    Bad 'Python was not found. Install it from python.org and run SETUP again'
} elseif (Get-ScheduledTask -TaskName $task -ErrorAction SilentlyContinue) {
    Ok "scheduled task '$task' exists (14:00 and 23:30)"
} elseif ($Check) {
    Bad 'scheduled task not created'
} elseif (Ask 'Save to GitHub automatically every day at 14:00 and 23:30?') {
    $pythonw = Join-Path (Split-Path -Parent $python) 'pythonw.exe'
    if (-not (Test-Path $pythonw)) { $pythonw = $python }
    $action   = New-ScheduledTaskAction -Execute $pythonw -Argument "`"$PSScriptRoot\sync.py`" --auto" -WorkingDirectory $root
    $triggers = @((New-ScheduledTaskTrigger -Daily -At '14:00'), (New-ScheduledTaskTrigger -Daily -At '23:30'))
    $options  = New-ScheduledTaskSettingsSet -StartWhenAvailable -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -ExecutionTimeLimit (New-TimeSpan -Minutes 15)
    Register-ScheduledTask -TaskName $task -Action $action -Trigger $triggers -Settings $options -Description 'Commits and uploads ICPC solutions' | Out-Null
    Ok 'created. If the computer is off at that time, it runs when you turn it on'
} else { Bad 'automatic saving is off. SYNC NOW.bat still works' }

# ---------------------------------------------------------------- 6
Title '6/6  Browser extension (only you can add it)'
$store = 'https://chromewebstore.google.com/detail/competitive-companion/cjnmckjndlpiamhfimnnjmnckgghkjbl'
Info 'Competitive Companion sends the problem from the browser to CP Editor.'
Info 'It needs no configuration: port 10045 and Ctrl+Shift+U are its defaults.'
if ($Check) { Info $store }
elseif (Ask 'Open its page in Brave now?') {
    try { Start-Process 'brave.exe' $store } catch { Start-Process $store }
}

Title 'Result'
if ($issues.Count -eq 0) { Write-Host '   Everything is ready.' -ForegroundColor Green }
else { Write-Host '   Still pending:' -ForegroundColor Yellow; $issues | ForEach-Object { Write-Host "    - $_" } }
Write-Host ''
