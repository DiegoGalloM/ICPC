// Problem: A. Games on the Train
// URL: https://codeforces.com/contest/2236/problem/A

#include <bits/stdc++.h>
using namespace std;

int solve(){
    int n;
    cin >> n;
    int min = 7;
    int max = 0;
    //vector<int> nums(n);
    //Obtengo el mayor y el menor para poder comparar
    for(int i = 0; i < n; i ++){
        int h;
        cin >> h;
        //nums[i] = h;
        if (h < min){
            min = h;
        }
        if (h > max){
            max = h;
        }
    }
    //Reviso caso donde son todos iguales
    if (max == min){
        return 1;
    }
    int ans = max - min + 1;
    return ans;

}

int main(){
    int t;
    cin >> t;
    while(t--){
        cout << solve() << endl;
    }

    return 0;
}