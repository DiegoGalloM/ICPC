// Problem: A. Cifera
// URL: https://codeforces.com/contest/114/problem/A

#include <bits/stdc++.h>
using namespace std;

long long solve(long long k, long long l){

    int power = 0;
    long long ans = k;
    while(ans < l){
        ans*=k;
        power +=1;
    }
    if (ans != l){
        return -1;
    }
    return power;

}

int main(){
    long long k, l;
    cin >> k >> l;
    long long ans = solve(k,l);
    //Si devuelve un número diferente a cero sí se puede
    if (ans == -1){
        cout << "NO" << endl;
    }
    else {
        cout << "YES" << endl;
        cout << ans << endl;
    }

    return 0;
}