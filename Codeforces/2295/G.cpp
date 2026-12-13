#include <bits/stdc++.h>
using namespace std;

const int MAXN = 5000000;
const long long MOD = 1e+9 + 7;
vector<int> phi(MAXN + 1);

void sieve(){
    for(int i = 0; i <= MAXN;i++){
        phi[i] = i; //para los que aún no se han tocado
    }
    for(int i = 2; i <= MAXN; i++){
        if(phi[i] == i){ // significa que i es primo entonces recorro todos lso primos
            for(int j = i; j <= MAXN; j += i){
                phi[j] -= (phi[j] / i);
            }
        }
    }
}

void solve(){
    long long n;
    cin >> n;

    long long ans = 0;
    // first sum
    for(long long e = 1; e <= n; e++){
        long long k = n/e;
        long long k3 = (k * k%MOD) * k%MOD;
        ans = (ans + phi[e] * k3) % MOD;
    }

    // second sum & 3 sum
    for(long long p = 1; p <= n; p *=2){
        long long M = n / p;
        for(long long e = 1; e <= M; e+=2){ // para ir por todos los impares
            long long q = M /e;
            long long k = (q + 1) / 2;
            long long k3 = (k * k % MOD) * k % MOD;
            ans = (ans + p % MOD * (phi[e] * k3 % MOD)) % MOD;
        }
    }

    cout << ans << "\n";
}

int main(){
    sieve();
    int t;
    cin >> t;
    while(t--){
        solve();
    }

    return 0;
}