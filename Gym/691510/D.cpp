// Problem: D. Mysterious Present
// URL: https://codeforces.com/gym/691510/problem/D

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, w, h;
    cin >> n >> w >> h;
    vector<tuple<int, int, int>> envelopes;
    envelopes.reserve(n);
    for (int i = 0; i < n; i++){
        int wi, hi;
        cin >> wi >> hi;
        envelopes.emplace_back(wi, hi, i);
    }

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Keep only envelopes that can contain the card (strictly larger)
    vector<tuple<int,int,int>> a;
    a.reserve(n);
    for (auto &t : envelopes) {
        if (get<0>(t) > w && get<1>(t) > h) a.emplace_back(t);
    }

    if (a.empty()) {
        cout << 0 << '\n';
        return 0;
    }

    sort(a.begin(), a.end(), [](const auto &x, const auto &y){
        if (get<0>(x) != get<0>(y)) return get<0>(x) < get<0>(y);
        return get<1>(x) < get<1>(y);
    });

    int m = (int)a.size();
    vector<int> dp(m, 1), prev(m, -1);
    int best = 0;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < i; ++j) {
            if (get<0>(a[i]) > get<0>(a[j]) && get<1>(a[i]) > get<1>(a[j])) {
                if (dp[j] + 1 > dp[i]) {
                    dp[i] = dp[j] + 1;
                    prev[i] = j;
                }
            }
        }
        if (dp[i] > dp[best]) best = i;
    }

    int chain_size = dp[best];
    cout << chain_size << '\n';

    vector<int> ans;
    for (int cur = best; cur != -1; cur = prev[cur])
        ans.push_back(get<2>(a[cur]) + 1);
    reverse(ans.begin(), ans.end());
    for (int id : ans) cout << id << ' ';
    cout << '\n';

    return 0;
}

