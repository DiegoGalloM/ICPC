#include <bits/stdc++.h>
using namespace std;

void solve(){
    long long n, x;
    cin >> n >> x;
    string ans = "";
    bool valid = true;
    vector<long long> a(n,0);
    for(long long i = 0; i < n; i++){
        cin >> a[i];
    }

    for(long long i = 0; i < n; i++){
        if(i == 0){
            ans += "-";
        }
        else{
            if(a[i] >= a[i-1]){
                ans += "-";
            }
            else{
                // if both work choose the smallest
                if(a[i] + x >= a[i-1] && a[i] * x >= a[i-1]){
                    if(a[i] + x < a[i]*x){
                        ans += "+";
                        a[i] = a[i] + x;
                    }
                    else{
                        ans += "*";
                        a[i] = a[i] * x;
                    }
                }
                else if(a[i] * x >= a[i-1]){
                    ans += "*";
                    a[i] = a[i] * x;
                }
                else if(a[i] + x >= a[i-1]){
                    ans +="+";
                    a[i] = a[i] + x;
                }
                else{
                    cout << -1 << endl;
                    return;
                }
            }
        }
    }   
    cout << ans << endl;   
}

int main(){
    long long t;
    cin >> t;
    while(t--){
        solve();
    }
    return 0;
}