// Problem: B. Interesting drink
// URL: https://codeforces.com/contest/706/problem/B

#include <bits/stdc++.h>
using namespace std;

int solve(int moneyAvailable, vector<int> prices){
    //Se le tiene que restar data.begin porque devuelve un apuntador, 
    int upper = upper_bound(prices.begin(),prices.end(),moneyAvailable) - prices.begin();
    return upper;
}
int main(){
    int n, days;
    cin >> n;
    vector<int> prices;
    for (int i = 0; i < n; i++){
        int price;
        cin >> price;
        prices.push_back(price);
    }
    // Ordenar los costos para no hacer barrido simepre
    sort(prices.begin(), prices.end());

    cin >> days;
    for(int i = 0; i < days; i++){
        int moneyAvailable;
        cin >> moneyAvailable;
        cout << solve(moneyAvailable, prices) << endl;
    }

    // Utilizo upperbound para determinar el número de tiendas previas a las que puede comprar

    return 0;
}