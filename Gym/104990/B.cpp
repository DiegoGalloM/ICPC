// Problem: B. Balindromes
// URL: https://codeforces.com/gym/104990/problem/B

#include <bits//stdc++.h>

using namespace std;


long long countUpTo(long long x){
    //Add all palindromes from length 1 to n-1
    long long palindromes = 0;
    int length = to_string(x).length();
    if ((length) == 1){
            palindromes = x;
            return (palindromes);
        }
    for (long long i = 1; i <= (length)-1; i++){
        // Si son pares tiene que encontrar el número de abajo (en longitud) y multiplicarlo por 2
        int zeros = (i-1)/2;
        palindromes += (9*pow(10,zeros));
    }

    // Add all palindromes from length n. Es length + 1 para números impares y tener en cuenta el "medio"
    string half = to_string(x).substr(0,(length+1)/2);
    long long prefix = stoll(half);
    int prefixLength = to_string(prefix).length();
    long long base = pow(10,(prefixLength-1));
    string rev = to_string(prefix);
    if (length%2 != 0){
        rev.pop_back();
    }    
    reverse(rev.begin(),rev.end());
    string result = to_string(prefix)+rev;
    if (stoll(result) > x){
        palindromes += prefix - base;
    }
    else{
        palindromes += prefix-base+1;
    }
    return palindromes;
}

long long findPalindromes(pair<long long, long long> query){
    long long l = query.first;
    long long r = query.second;
    return (countUpTo(r)-countUpTo(l-1));
}

int main() {
    long long q;
    cin >> q;
    vector<pair<long long,long long>> queries;

    for (long long i = 0; i < q; i++){
        long long l, r;
        cin >> l >> r;
        queries.push_back({l,r});
    }

    for (long long i = 0; i < q; i++){
        long long result = findPalindromes(queries[i]);
        cout << result << endl;
    }        

    return 0;
}