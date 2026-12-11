#include <bits/stdc++.h>
using namespace std;

int countCoord(set<long long> &coord, long long start, long long end){
    int counter = 0;
    auto it = coord.upper_bound(start);
    while(it != coord.end() && *it < end){
        counter++;
        ++it;
    }
    return counter;
}

void solve(){
    long long n;
    cin >> n;
    string s = "";
    char curr;
    for(int i = 0; i < n; i++){
        cin >> curr;
        s += curr;
    }
    map<long long, set<long long>> xByY; //horizontal
    map<long long, set<long long>> yByX; //verticla
    pair<long long, long long> coord = {0, 0};
    //inserción en el set de las coordenadas 0 0
    xByY[0].insert(0);
    yByX[0].insert(0);
    //recorrido de todo el string
    long long newX = 0;
    long long newY = 0;
    long long passOvers = 0;
    for(long long i = 0; i < n; i++) {
        if(s[i] == 'L'){
            newX = coord.first - (1LL << i);
            passOvers += countCoord(xByY[coord.second], min(coord.first, newX), max(coord.first, newX));
            xByY[coord.second].insert(newX);
            yByX[newX].insert(coord.second);
            coord.first = newX;
            
        }
        else if (s[i] == 'R'){
            newX = coord.first + (1LL << i);
            passOvers += countCoord(xByY[coord.second], min(coord.first, newX), max(coord.first, newX));
            xByY[coord.second].insert(newX);
            yByX[newX].insert(coord.second);
            coord.first = newX;
        }
        else if( s[i] == 'U'){
            newY = coord.second + (1LL << i);
            passOvers += countCoord(yByX[coord.first], min(coord.second, newY), max(coord.second, newY));
            yByX[coord.first].insert(newY);
            xByY[newY].insert(coord.first);
            coord.second = newY;
        }
        else{
            // Its going down
            newY = coord.second - (1LL << i);
            passOvers += countCoord(yByX[coord.first], min(coord.second, newY), max(coord.second, newY));
            yByX[coord.first].insert(newY);
            xByY[newY].insert(coord.first);
            coord.second = newY;
        }
    }
    cout << passOvers << endl;
}

int main(){
    long long t;
    cin >> t;
    while(t--){
        solve();
    }
    return 0;
}