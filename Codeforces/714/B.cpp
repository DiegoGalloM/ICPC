// Problem: B. Filya and Homework
// URL: https://codeforces.com/contest/714/problem/B

#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;

    set<int> targets;
    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;
        targets.insert(value);
    }
    
    if (targets.size() <= 2) {
        cout << "YES" << endl;
    }
    else if (targets.size() == 3){
        auto start = targets.begin();
        int a = *start++;
        int b = *start++;
        int c = *start;
        
        if ((c-b) == (b-a)) {
            cout << "YES" << endl;
        }
        else {
            cout << "NO" << endl;
        }
    }
    else {
        cout << "NO" << endl;
    }
    
    return 0;
}