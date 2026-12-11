#include <bits/stdc++.h>
using namespace std;

void solve(){
    long long n;
    string s;
    cin >> n >> s;

    int eje = -1;
    int dir = 0;
    int racha = 0;
    long long total = 0;

    for (char a : s) {
        int nuevoEje = (a == 'L' || a == 'R') ? 0 : 1;
        int nuevaDir = (a == 'R' || a == 'U') ? 1 : -1;

        if (eje == -1 || nuevoEje != eje) {
            racha = 1;
        }
        else{
            if (nuevaDir != dir) {
                total += racha;
            }
            ++racha;
        }

        eje = nuevoEje;
        dir = nuevaDir;
    }

    cout << total << '\n';
}

int main(){
    int t;
    cin >> t;
    while(t--){
        solve();
    }
    return 0;
}