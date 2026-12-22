// Usage: dbg(x); dbg(l, r, m);   prints to stderr, so it never breaks the output
#define dbg(...) cerr << "[" << #__VA_ARGS__ << "]:", _dbg(__VA_ARGS__)
template <typename... A> void _dbg(const A&... a) { ((cerr << " " << a), ...); cerr << "\n"; }
