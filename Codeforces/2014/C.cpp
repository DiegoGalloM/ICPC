#include <bits/stdc++.h>
using namespace std;

long long unhappy(vector<long long> &a, long long &n, long long &total, long long &mid){
    long long totalUnhappy = 0;
    for(long long i = 0; i < n; i++){
        if(2*n*a[i] < total + mid){
            totalUnhappy++;
        }
    }
    return totalUnhappy;
}

long long binarySearch(vector<long long> &a, long long &n, long long &total, long long &richest){
    if(n == 1 || n == 2){
        return -1;
    }
    long long l = -1, r = 2*n*richest;
    while(r - l != 1){
        long long mid = (l + r)/2;
        long long f_m = unhappy(a, n, total, mid);
        if(f_m > (n/2)){
            r = mid;
        }
        else{
            l = mid;
        }
    }
    return r;
}

void solve(){
    long long n, total = 0, richest = 0;
    cin >> n;
    vector<long long> a(n);
    for(long long i = 0; i < n; i++){
        cin >> a[i];
        total += a[i];
        richest = max(richest, a[i]);
    }
    sort(a.begin(), a.end());
    cout << binarySearch(a, n, total, richest) << endl;


}

int main(){
    int t; 
    cin >> t;
    while(t--){
        solve();
    }
    return 0;
}