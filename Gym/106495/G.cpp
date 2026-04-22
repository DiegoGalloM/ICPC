// Problem: G. Gerald the mudcrab
// URL: https://codeforces.com/gym/106495/problem/G

#include <bits//stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    set<int> engravings;

    for (int i = 0; i < n; i++){
        int a;
        cin >> a;
        engravings.insert(a);
    }

    size_t elements = engravings.size();
    int trips = n - elements;
    cout << trips; 
    
    return 0;
}