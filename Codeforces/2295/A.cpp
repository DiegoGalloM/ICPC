#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n, minimum = -1;
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++){
        cin >> a[i];
        if(a[i] % 3 == 0 || (a[i] + 2) % 3 == 0){
            if(minimum == -1){
                minimum = a[i];
            }
            else{
                minimum = min(minimum, a[i]);
            }
        } 
    }
    if(minimum != -1){
        cout << minimum << endl;
    }
    else {
        cout << -1 << endl;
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