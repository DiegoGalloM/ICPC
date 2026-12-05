#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n; cin >> n;
    string s = "";
    char c, last;
    bool diferente = false;
    for(int i = 0; i < n; ++i){
        cin >> c;
        if(i == 0){
            // El primero sí o sí debo guardarlo
            s += c;
            last = c;
        }
        else if (c != last){
            diferente = true;
            continue;
        }
        else if (c == last && !diferente){
            s += c;
        }
    }
    cout << s.size() << endl;


}   

int main(){
    int t; cin >> t;
    while(t--){
        solve();
    }    


    return 0;

}