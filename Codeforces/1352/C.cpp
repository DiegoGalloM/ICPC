#include <bits/stdc++.h>
using namespace std;

long long kDivisor(long long &m, long long &n){
    return (m - m/n);
}

long long binarySearch(long long &n, long long &k){
    long long l = 0;
    long long r = n*k;
    while(r - l != 1){
        long long mid = (l + r)/2;
        long long f_m = kDivisor(mid, n);
        if(f_m >= k){
            r = mid;
        }
        else {
            l = mid;
        }
    }
    return r;
}

void solve(){
    long long n, k;
    cin >> n >> k;
    cout << binarySearch(n, k) << endl;
}

int main(){
    int t;
    cin >> t;
    while(t--){
        solve();
    }
    return 0;
}