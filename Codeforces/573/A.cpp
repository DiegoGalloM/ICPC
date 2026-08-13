// Problem: A. Bear and Poker
// URL: https://codeforces.com/contest/573/problem/A

#include <iostream>
#include <vector>
#include <set>
using namespace std;

string solve(int n) {
    set<int> bets;
    for (int i = 0; i < n; i++){
        int a;
        cin >> a;
        //Todos deben llegar al mismo residuo
        while( a%2 == 0){
            a/=2;
        }
        while(a%3 == 0){
            a/=3;
        }
        //Guardo el residuo en el set
        bets.insert(a);
    }
    if (bets.size() == 1){
        return "YES";
    }
    return "NO";
    

}

int main(){
    int n;

    cin >> n;

    cout << solve(n) << endl;

    return 0;
}