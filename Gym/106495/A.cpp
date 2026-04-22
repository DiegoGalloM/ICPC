// Problem: A. Anxiety at the restaurant
// URL: https://codeforces.com/gym/106495/problem/A

#include <bits/stdc++.h>

using namespace std;

int main(){
    int n, m, price, paid;
    int total = 0;
    int moneyAvailable = 0;
    cin >> n >> m;

    for (int i = 0; i < n; i++){
        cin >> price;
        total += price;
    }
    
    for (int i = 0; i < m; i++){
        cin >> paid;
        moneyAvailable += paid;
    }

    if (moneyAvailable > total*1.1){
        cout << "YES";
    }
    else {
        cout << "NO";
    }
    
    return 0;
}