#include <bits/stdc++.h>
using namespace std;

void solve(){
    long long n, m, k;
    cin >> n >> m >> k;
    long long d = (k + n -1)/n; // mayor valor de escritorios
    long long e = m - d;

    cout << (d + (e+1) - 1)/(e+1) << "\n";

}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--){
        solve();
    }
    return 0;
}