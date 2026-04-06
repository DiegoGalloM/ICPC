// Problem: B. Sort the Array
// URL: https://codeforces.com/contest/451/problem/B

#include <bits/stdc++.h>
using namespace std;


pair<int, int> findDecreasingSegment(const vector<int>& elements) {
    int n = elements.size();
    int start = -1, end = -1;
    
    for (int i = 0; i < n - 1; ++i) {
        if (elements[i] > elements[i + 1]) {
            if (start == -1) {
                start = i;  
            }
            end = i + 1;  // Posición que sigue bajando
        } else if (start != -1) {
            break;
        }
    }
    
    return {start, end};
}

int main() {
    int n;
    cin >> n;

    vector<int> elements(n);
    for (int i = 0; i < n; ++i) {
        cin >> elements[i];
    }

    if (is_sorted(elements.begin(), elements.end())) {
        cout << "yes\n";
        cout << 1 << " " << 1;
    } else {
        auto [start, end] = findDecreasingSegment(elements);
        
        if (start == -1) {
            cout << "no\n";
        } else {
            reverse(elements.begin() + start, elements.begin() + end + 1); // Reverse es [start, end)
            
            if (is_sorted(elements.begin(), elements.end())) {
                cout << "yes\n";
                cout << start + 1<< " " << end + 1;
            } else {
                cout << "no\n";
            }
        }
    }

    return 0;
}

