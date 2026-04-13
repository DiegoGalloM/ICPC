// Problem: D. Dynamic Park Pricing
// URL: https://codeforces.com/gym/104990/problem/D

#include <bits/stdc++.h>

using namespace std;

int main() {
    int h, m, n;
    cin >> h >> m;
    cin >> n;
    int totalMin = (h*60) + (m);
    int allowedMin = 0;
    int cost = 0;
    vector<pair<int,int>> tiers;

    for (int i = 0; i < n; i++){
        int x, y;
        cin >> x >> y;
        tiers.push_back({x,y});
        allowedMin += x;
    }


    if (totalMin >= allowedMin){
        for (int i = 0; i < n; i++){
            int time = tiers[i].first;
            int fee = tiers[i].second;
            cost += time*fee;
        }
        cout << cost;
        return 0;
    }

    int remaining = totalMin;
    for (int i = 0; i < n && remaining > 0; i++){
            int time = tiers[i].first;
            int fee = tiers[i].second;
            int taken = min(remaining, time);
            cost += taken * fee;
            remaining -= taken;
        }
    cout << cost;            


    return 0;
}