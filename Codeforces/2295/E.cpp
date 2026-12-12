#include <bits/stdc++.h>
using namespace std;

void solve(){
    long long n;
    cin >> n;
    vector<pair<long long, long long>> pairs(n);
    for(long long i = 0; i < n; i++){
        cin >> pairs[i].first >> pairs[i].second;
    }
    sort(pairs.begin(), pairs.end());

    vector<long long> tails;
    tails.push_back(pairs[0].second);
    long long prev = 0;
    for(long long i = 1; i < n; i++){
        long long y = pairs[i].second;
        if (y >= tails[prev]){
            tails.push_back(y);
            prev++;
        }
        else{
            for(int j = 0; j < tails.size(); j++){
                if(tails[j] > y){
                    tails[j] = y;
                    break;
                }
            }
        }
    }
    cout << tails.size() << endl;
}

int main(){
    int t;
    cin >> t;
    while(t--){
        solve();
    }
    return 0;
}