#include <bits/stdc++.h>
using namespace std;

void solve(){
    long long n;
    cin >> n;
    vector<long long> a(n);
    vector<long long> ans(n);
    for(long long i = 0; i < n; i++){
        cin >> a[i];
    }
    long long total = 0;
    for(long long i = 0; i < n; i++){
        total += a[i];
        if(i == 0){
            ans[i] = a[i];
        }
        else{
            long long alcanza = total/(i + 1);
            ans[i] = min(ans[i-1], alcanza);
        }

        cout << ans[i] << " ";
    }
    cout << "\n";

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