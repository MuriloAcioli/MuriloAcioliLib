// Problema Clássico: Dice combinations

// Usando um dado de 6 faces, quantas maneiras tem
// de obter a soma N?

// Fórmula obtida: C(N) = C(N-1) + C(N-2) + ... + C(N-6)
// Código:

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll mod = 1e9 + 7;
vector<ll> memo;

ll solve(ll n){
    if(n==0){
        memo[0] = 1;
        return 1;
    }
    else if(memo[n]!=-1){
        return memo[n];
    }
    else{
        ll resp = 0;
        for(ll i=(n-6);i<=(n-1);i++){
            if(i<0){
                continue;
            }
            resp += solve(i);
            resp %= mod;
        }
        memo[n] = resp;
        return resp;
    }
}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    ll n;
    cin>>n;

    memo.resize(n+1,-1);

    cout<<solve(n);

    return 0;
}
C++
