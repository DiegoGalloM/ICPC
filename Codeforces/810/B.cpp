// Problem: B. Summer sell-off
// URL: https://codeforces.com/contest/810/problem/B

#include <bits/stdc++.h>
using namespace std;

vector<pair<long long,long long>> doubleProducts(const vector<pair<long long,long long>>& days, const vector<int>& selectedDays){
    vector<pair<long long,long long>> updatedDays = days;

    for (int dayIndex : selectedDays){
        if (dayIndex >= 0 && dayIndex < static_cast<int>(updatedDays.size())){
            updatedDays[dayIndex].first *= 2LL;
        }
    }

    return updatedDays;
}

long long totalProducts(const vector<pair<long long,long long>>& doubledDays){
    long long total = 0;
    for (const auto& day : doubledDays){
        total += min(day.first, day.second);
    }

    return total;
}

int main(){
    int n, f;
    cin >> n >> f;
    vector<pair<long long,long long>> days;
    for (int i = 0; i < n; i++){
        long long k, l;
        cin >> k >> l;
        days.push_back({k, l});
    }  

    if (f == 0){
        cout << (totalProducts(days)) << endl;
    }
    else{

        vector<pair<long long,int>> gains;
        for (int i = 0; i < n; ++i) {
            long long before = min(days[i].first, days[i].second);
            long long after = min(days[i].first * 2LL, days[i].second);
            gains.push_back({after - before, i});
        }
    
        sort(gains.rbegin(), gains.rend());
    
        vector<int> selectedDays;
        for (int i = 0; i < f && i < n; ++i) {
            if (gains[i].first > 0) {
                selectedDays.push_back(gains[i].second);
            }
        }
    
        vector<pair<long long,long long>> doubledDays = doubleProducts(days, selectedDays);
        cout << totalProducts(doubledDays) << '\n';
    }

    return 0;
}