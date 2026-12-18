// Problem: A. Binary Search
// URL: https://codeforces.com/gym/283911/problem/A

#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, x;
    cin >> n >> k;
    vector<int> a(n);
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }
    for(int i = 0; i < k; i++){
        cin >> x;
        int l = -1, r = n; // a[l] < x; a[r] >= x;
        while(r - l > 1){
            int mid = l + (r-l) / 2;
            if(a[mid] < x){
                l = mid;
            } else{
                r = mid;
            }
        }
        if(r < n && a[r] == x){
            cout << "YES\n";
        }
        else{
            cout << "NO\n";
        }
    }
}