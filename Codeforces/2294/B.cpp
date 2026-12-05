#include <bits/stdc++.h>
using namespace std;

bool solve(){
    long long x, k, xmin, xmax;
    cin >> x >> k;
    if(k%2 == 0){
        xmin = 3 * (k/2);
        xmax = 5 * (k/2);
    }
    else{
        xmin = 3 * (k/2) + 1;
        xmax = 5 * (k/2) + 3;
    }

    return (xmin <= x && x <= xmax);

}

int main(){
    int t; cin >> t;
    while(t--){
        if(solve()){
            cout << "YES" << endl;
        }
        else{
            cout << "NO" << endl;
        }
    }



    return 0;

}