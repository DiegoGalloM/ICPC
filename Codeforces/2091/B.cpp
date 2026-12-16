#include <bits/stdc++.h>
using namespace std;

void solve(){
    long long n, x;
    cin >> n >> x;
    vector<long long> a(n);
    for(long long i = 0; i < n; i++){
        cin >> a[i];
    }
    sort(a.begin(), a.end(), greater<long long>());
    long long equipos = 0;
    long long k = 0;
    for(long long &v : a){
        k++;
        if(k*v >= x){
            equipos++;
            k = 0;
        }
    }
    cout << equipos << "\n";

}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--){
        solve();
    }
}