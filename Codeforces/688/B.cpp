// Problem: B. Lovely Palindromes
// URL: https://codeforces.com/contest/688/problem/B

#include <bits/stdc++.h>

using namespace std;

int main() {
    string n;
    cin >> n;
    string rev = n;
    reverse(rev.begin(), rev.end());
    string ans = n + rev;
    cout << ans;

    return 0;
}