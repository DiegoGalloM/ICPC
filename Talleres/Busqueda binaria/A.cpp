// A. Binary Search
// December 8 - 2026
#include <bits/stdc++.h>
using namespace std;

bool binarySearch(int query, vector<int> &a, int n){
    int l = 0, r = n-1;
    while(l <= r){
        int mid = (l + r) / 2;
        if(query == a[mid]){
            return true;
        }
        else if (query < a[mid]){
            r = mid - 1;
        }
        else{
            l = mid + 1;
        }
    }
    return false;
}

int main(){
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }
    // procesamiento de cada query llamando a la función binary search de una
    int query;
    for(int i = 0; i < k; i++){
        cin >> query;
        if(binarySearch(query, a, n)){
            cout << "YES" << endl;
        }
        else{
            cout << "NO" << endl;
        }
    }
}