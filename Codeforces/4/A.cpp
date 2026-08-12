// Problem: A. Watermelon
// URL: https://codeforces.com/contest/4/problem/A

#include <iostream>
using namespace std;

string solve(int n){
    if (n%2 != 0 || n == 2){
        return "NO";
    }
    else {
        return "YES";
    }
}
    
int main() {
    //Obtiene el número
    int n;
    cin >> n;
    cout << solve(n) << endl;

    return 0;
}