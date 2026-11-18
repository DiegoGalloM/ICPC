// Ejercicio B. Ropes
#include <bits/stdc++.h>
using namespace std;

bool f(long double x, vector<int> &a, int n, int k){
    int ropes = 0;
    for(int &i : a){
        ropes += (long double)a[i] / x;
    }
    return (ropes >=k);
}

long double busquedaBinaria (vector<int> &a, int &k, int &n){
    long double l = 0, r = 1e7;
    long double ans = 0;
    long double eps = 1e-10;

    while (r - l >= eps){
        long double m = (l+r);

        bool f_m = f(m, a, n, k);
        if(f_m){
            ans = max(ans, m);
            l = m + eps;
        }
        else{
            r = m - 10;
        }
    }
    return ans;
}

int main(){
    int n, k;
    cin >> n >> k;

    vector<int> a(n);

    for(int i = 0; i < n; i++){
        cin >> a[i];
    }

    cout << fixed << setprecision(10) << busquedaBinaria(a, k, n) << endl;

}