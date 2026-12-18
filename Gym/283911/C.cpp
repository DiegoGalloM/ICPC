// Problem: C. Closest to the Right
// URL: https://codeforces.com/gym/283911/problem/C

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
        int l = -1; // a[l] < x
        int r = n; // a[r] >= x
        while(r - l > 1){
            int mid = l + (r - l) / 2;
            if(a[mid] < x){
                l = mid;
            }
            else{
                r = mid;
            }
        }
        cout << r + 1 << "\n";
    }
}