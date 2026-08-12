// Problem: A. Broken Keyboard
// URL: https://codeforces.com/contest/1251/problem/A

#include <iostream>
#include <vector>

using namespace std;

string solve(){
    string s;
    cin >> s;
    bool arr[26] = {false};
    for (int i = 0; i < s.size(); i++){
        //si no es el último y no es igual al siguiente está bien
        if(i == s.size() - 1 || s[i] != s[i + 1]){
            arr[s[i] - 'a'] = true;
        }
        else {
            i++;
        }
    }
    string res = "";
    for(int i = 0; i < 26; i++){
        if (arr[i]){
            //con esto se obtiene el caracter de la letra correspondiente
            //si empieza en 0 es a y así
            char ch = ('a' + i);
            res = res + ch;
        }
    }
    return res;
}

int main() {

    int t;
    cin >> t;
    for(int i = 0; i < t; i++){
        cout << solve() << endl;
    }

    return 0;
}