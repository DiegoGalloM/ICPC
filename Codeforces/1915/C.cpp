#include <bits/stdc++.h>
using namespace std;

bool binarySearch(vector<long long> &a, long long &n, long long &total){
    long long l = 0;
    long long r = sqrt(total);

    while(l <= r){
        long long mid = (l + r) / 2;
        long long f_m = mid*mid;

        if(f_m == total){
            return true;
        }
        else if(f_m < total){
            l = mid + 1;
        }
        else{
            r = mid -1;
        }
    }
    return false;
}

void solve(){
    long long n, total = 0;
    cin >> n;
    vector<long long> a(n);
    for(long long i = 0; i < n; i++){
        cin >> a[i];
        total +=a[i];
    }
    if(binarySearch(a, n, total)){
        cout << "YES\n";
    }
    else{
        cout << "NO\n";
    }
}

int main(){
    int t;
    cin >> t;
    while(t--){
        solve();
    }
    return 0;
}
