// First x where ok(x) is true. Needs: false false ... false true true ... true
// Invariant: ok(l) is false, ok(r) is true. The answer is r.
// On an array of size n: l = -1, r = n (r == n means "not found").
// On the answer: l = a value that never works, r = a value that always works.
ll l = -1, r = n;
while (r - l > 1) {
    ll m = l + (r - l) / 2;
    if (ok(m)) r = m;
    else l = m;
}
// answer: r
