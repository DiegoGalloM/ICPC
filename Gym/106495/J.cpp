// Problem: J. Just the right enchantment
// URL: https://codeforces.com/gym/106495/problem/J

#include <bits/stdc++.h>

using namespace std;

#define ll long long

int main() {
    ll MOD  = 1000000007;

    ll t;
    cin >> t;
    vector<ll> results(t);

    for (ll i = 0; i < t; i++){
        ll ingrediente;
        cin >> ingrediente;
        ll pares = ingrediente/2;
        ll impares = (ingrediente+1)/2;
        // por si los ingredientes no son suficientes
        if (ingrediente <= 2) results[i] = 0;
        else {
            //Pares Combinaciones paresC3
            ll combinacionesPares = (pares*(pares-1)*(pares-2))/6;
            // Combinaciones impares = 1 par + imparesC2
            ll combinacionesImpares = ((impares*(impares-1)/2));
            ll combinacionesTotales = combinacionesPares + (pares*combinacionesImpares);
            results[i] = combinacionesTotales%MOD;
        }
    }

    for (ll i = 0; i < t; i ++){
        cout << results[i] << endl;
    }


    return 0;
}