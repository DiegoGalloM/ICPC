#include <bits/stdc++.h>
using namespace std;

long long area(vector<long long> &heights, long long &mid){
    long long totalArea = 0;
    long long n = heights.size();
    for(long long i = 0; i < n; i++){
        totalArea = totalArea + max(static_cast<long long>(0), mid - heights[i]);
    }
    return totalArea;
}

long long binarySearch(vector<long long> &heights, long long &n, long long &x, long long &minimum){
    long long l = (x/n) + 1;// cuando todos los valores de a = 1
    long long r = minimum + x + 1; 
    while(r - l != 1){
        long long mid = (l + r) / 2;
        long long f_m = area(heights, mid);
        if(f_m <= x){
            l = mid;
        }
        else {
            r = mid;
        }
    }
    return l;
}

void solve(){
    long long n, x, minimum = INT32_MAX;
    cin >> n >> x;
    vector<long long> heights(n);
    for(long long i = 0 ; i < n; i++){
        cin >> heights[i];
        minimum = min(minimum, heights[i]);
    }
    cout << binarySearch(heights, n, x, minimum) << endl;
}

int main(){
    int t;
    cin >> t;
    while(t--){
        solve();
    }
    return 0;
}