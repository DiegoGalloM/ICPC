// Problem: D. Dragon King's Palace
// URL: https://codeforces.com/gym/106540/problem/D

#include <bits/stdc++.h>

using namespace std;

int main() {
    long long t;
    cin >> t;
    vector<string> answers;
    for (long long i = 0; i < t; i++){
        long long x1, y1, r1, x2, y2, r2;
        cin >> x1 >> y1 >> r1;
        cin >> x2 >> y2 >> r2;
        long long k;
        cin >> k;

        //Si el diametro de un círculo es mayor a k ya se cumple todo
        if (2*r1 >= k || 2*r2 >= k){
            answers.push_back("YES");
        }
        else{
            //Verificacion de que coinciden
    
            //d está al cuadrado0
            long long dx = x2 - x1;
            long long dy = y2 - y1;
    
            long long d = (dx*dx) + (dy*dy);
            if( d <= (r1+r2)*(r1+r2)){

                //Verificacion de la línea
                    //longitud max entre dos círculos = r1 + r2 + distancia entre centros
                    //k < r1+r2+dist
                    //dist > (k-r1-r2)^2 porque dist esta al cuadrado
                    if (d >= (k-r1-r2)*(k-r1-r2)){
                        answers.push_back("YES");
                    }
                    else{
                        answers.push_back("NO");
                    }
                
                //Si no está uno sobre el otro, la distancia sería r1 + r2 + d
            }
            else {
                answers.push_back("NO");
            }
        }
    }


    // Mostrar lso resultados
    for (auto s : answers){
        cout << s << endl;
    }

    return 0;
}