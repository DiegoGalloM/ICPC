// Problem: G. Game of Marbles
// URL: https://codeforces.com/gym/105809/problem/G

#include <bits/stdc++.h>
using namespace std;

int main(){

    int marbles;
    cin >> marbles;
    vector<int> n_marbles = {};

    int sebas_counter = 0;
    int sebo_counter = 0;

    for (int i = 0; i < marbles; i++) {
        int value = i;
        cin >> value;
        n_marbles.push_back(value);
    }

    for (int i = 0; i < marbles; i++) {

        if (n_marbles[i] % 2 == 0) {
            sebo_counter += 1;
        } else {
            sebas_counter +=1;
        }
    }

    if (sebas_counter >= sebo_counter) {
        cout << "Notbastian";
    } else {
            cout << "Sebastian";
         }
}