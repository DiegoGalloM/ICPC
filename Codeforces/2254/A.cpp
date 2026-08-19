// Problem: A. Riptide
// URL: https://codeforces.com/contest/2254/problem/A

#include <bits/stdc++.h>
using namespace std;

int rounds(int a, int b, int c){
    //Revisar si hay 2 iguales
    if (a == b || a == c || b == c){
        return 0;
    }
    //Ubicar el mínimo y el máximo
    if (a > b){
        swap(a, b);
    }
    if (b > c){
        swap(b, c);
    }
    if (a > b){
        swap(a,b);
    }

    //Una vez ya ordenados encontramos la diferencia
    int ans = min(b-a, c-b);
    return ans;
}

int main(){

    int t, a, b, c;
    cin >> t;
    for (int i = 0; i < t; i++){
        cin >> a >> b >> c;
        cout << rounds(a,b,c) << endl;
    }
    return 0;
}