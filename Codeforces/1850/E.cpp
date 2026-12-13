#include <bits/stdc++.h>
using namespace std;

long long area(long long &pic, long long &w){
    return ((pic + 2*w)*(pic + 2*w));
}

long long binarySearch(vector<long long> &pics, long long &n, long long &c, long long &minPic){
    long long l = 0;
    long long r = sqrt((c - minPic)/2);
    while(l <= r){
        long long w = (l + r) / 2;
        long long curArea = 0;
        long long cur = 0;
        // calculo del area
        while(cur < n && curArea <= c){
            curArea += area(pics[cur], w);
            cur++;
        }
        if(curArea == c){
            return w;
        }
        else if(curArea > c){
            
            r = w - 1;
        }
        else{
            l = w + 1;
        }
    }
    return -1;
}

void solve(){
    long long n, c, minPic = INT32_MAX;
    cin >> n >> c;
    vector<long long> pics(n);
    for(long long i = 0; i < n; i++){
        cin >> pics[i];
        minPic = min(minPic, pics[i]);
    }

    cout << binarySearch(pics, n, c, minPic) << endl;
}

int main(){
    long long t;
    cin >> t;
    while(t--){
        solve();
    }

    return 0;
}