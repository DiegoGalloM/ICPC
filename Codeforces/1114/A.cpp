// Problem: A. Got Any Grapes?
// URL: https://codeforces.com/contest/1114/problem/A

#include <iostream>

using namespace std;

string solve(int a, int b, int c, int x, int y, int z){
    if (x > a){
        return "NO";
    }
    //quitamos las que se comió andrew
    a -= x;
    //revisar Dmitry
    if (y > (a + b)){
        return "NO";
    }
    //en caso de que sí, quitar las restantes
    a = a+b-y;
    //Comparación final
    if (z > a+c){
        return "NO";
    }
    return "YES";
}

int main(){
    int a,b,c,x,y,z;
    cin >> x >> y >> z;
    cin >> a >> b >> c;

    cout << solve(a,b,c,x,y,z) << endl;
    //Revisar andrew
}