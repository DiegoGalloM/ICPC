// Problem: A. Serval and Bus
// URL: https://codeforces.com/contest/1153/problem/A

#include <iostream>
#include <cstdint>

using namespace std;

int main() {

    //Obtener la primera línea
    int n, t, s, d;
    cin >> n >> t;

    // COmo buscamos el menor tiempo, el primero es el máximo
    int bestTime = INT32_MAX;
    int mejorBus = 0;

    for (int i = 1; i <= n; i++){
        cin >> s >> d;
        while (s < t){
            s += d;
        }
        if (bestTime > s){
            bestTime = s;
            mejorBus = i;
        }
    }

    cout << mejorBus << endl;
    return 0;
}