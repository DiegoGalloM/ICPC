#include <bits/stdc++.h>
using namespace std;


int binarySearch(vector<int> &a, int x){
    int n = a.size()-1;
    int m = 



}

int main(){
    int n;
    vector<int> a(n);
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }
    sort(a.begin(), a.end());

    int k, l, r; cin >> k;

    for(int i = 0; i < k; i++){
        cin >> l >> r;
        cout << binarySearch(a, l, r) << " ";
    }
    return 0;
}