// Problem: A. Apartment Tycoon
// URL: https://codeforces.com/gym/104990/problem/A

#include <bits/stdc++.h>

using namespace std;

int main() {
    int a,b,c;
    cin >> a >> b >> c;

    int aptCurrent = 1;
    int moneyCurrent = 0;
    int month = 0;

    if (c == 1){
        cout << 0;
        return 0;
    }

    while (aptCurrent < c){
        month++;
        moneyCurrent = moneyCurrent + (aptCurrent*b);
        while (aptCurrent < c && moneyCurrent >= a){
            moneyCurrent = moneyCurrent - a;
            aptCurrent++;
        }
    }

    cout << month;

    return 0;
}