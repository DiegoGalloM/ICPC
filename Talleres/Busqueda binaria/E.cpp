// Ecuación
// hallar un valor de x tal que x^2 + sqrt(x) = C
#include <bits/stdc++.h>
using namespace std;

long double f(long double &x){
    return (x * x + sqrt(x));
}


long double busquedaBinaria(long double &x){
    long double l = 0, r = 1e10;
    long double ans = 0;

    // Como estamos trabajando con decimales, es posible que nunca sean exactamente iguales
    long double eps = 1e-9;
    while(r - l >= eps){
        long double m = (l + r) / 2;
    
        long double f_m = f(m);

        if(f_m <= x){
            ans = max(ans, m);
            l = m;
        }
        else {
            r = m;
        }
    }
    return ans;
}

int main(){
    long double c; cin >> c;
    // Long double 

    cout << fixed << setprecision(10) << busquedaBinaria(c) << endl;
    // fixed y set precision es para mostrar todos los valores enteros ahí
    return 0;
}