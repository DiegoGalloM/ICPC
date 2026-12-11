#include <bits/stdc++.h>
using namespace std;

void solve(){
    long long n, dist = 0, pos = 0, val;
    cin >> n;
    unordered_map<long long, long long> p;
    for(long long i = 0; i < n; i++){
        cin >> val;
        p[val] = i;
    }

    for(long long i = n; i > 0; i--){
        dist += abs(pos - p[i]);
        pos = p[i];
    }

    cout << dist << endl;
}

int main(){
    long long t;
    cin >> t;
    while(t--){
        solve();
    }
    return 0;
}