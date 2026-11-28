#include <bits/stdc++.h>
using namespace std;

using ll = long long;

/* ============================================================================
   CONCEITO: POLYNOMIAL ROLLING HASH (STRING HASHING)
   Ideia: Transformar uma string em um número na base P (como um sistema 
   numérico) para comparar substrings em O(1) em vez de O(N).
   
   Ex: "cab" = [3, 1, 2] -> 3*P^2 + 1*P^1 + 2*P^0
============================================================================ */

struct StringHash {
    // 1. BASES (P) E MÓDULOS (M):
    // - P deve ser primo e maior que o tamanho do alfabeto (ex: > 26).
    // - M deve ser um primo grande (~1e9) para evitar overflow e colisões.
    // - Usamos HASH DUPLO ({h1, h2}) para a chance de colisão ser ~1/(M1*M2).
    static const ll P1 = 31, P2 = 37;
    static const ll M1 = 1e9 + 33, M2 = 1e9 + 93;

    int n;
    vector<ll> pref1, pref2; // Guarda o hash dos prefixos: pref[i] = hash de s[0..i-1]
    vector<ll> pow1, pow2;   // Guarda as potências pré-calculadas: pow[i] = P^i % M

    // 2. CONSTRUÇÃO - O(N):
    StringHash(const string& s) {
        n = s.size();
        pref1.assign(n + 1, 0);
        pref2.assign(n + 1, 0);
        pow1.assign(n + 1, 1);
        pow2.assign(n + 1, 1);

        for (int i = 0; i < n; i++) {
            // IMPORTANTE: Evitar que algum caractere tenha valor 0!
            // Se 'a' == 0, então "a" (0) e "aa" (0*P + 0) teriam o mesmo hash.
            ll val = s[i] - 'a' + 1;

            // Desloca o número anterior para a esquerda (* P) e soma o novo dígito
            pref1[i + 1] = (pref1[i] * P1 + val) % M1;
            pref2[i + 1] = (pref2[i] * P2 + val) % M2;

            // Atualiza as potências de P
            pow1[i + 1] = (pow1[i] * P1) % M1;
            pow2[i + 1] = (pow2[i] * P2) % M2;
        }
    }

    // 3. CONSULTA DE SUBSTRING - O(1):
    // Retorna o hash do intervalo fechado [l, r] (0-indexado).
    pair<ll, ll> get(int l, int r) {
        int len = r - l + 1;

        // Fórmula: Hash(l..r) = pref[r+1] - pref[l] * P^(tamanho)
        // Analogia decimal: para pegar "82" em "5829", fazemos 582 - (5 * 10^2).
        // Somamos "+ M" antes do "% M" final porque a subtração em C++ pode dar negativo.
        ll h1 = (pref1[r + 1] - (pref1[l] * pow1[len]) % M1 + M1) % M1;
        ll h2 = (pref2[r + 1] - (pref2[l] * pow2[len]) % M2 + M2) % M2;

        return {h1, h2};
    }
};

/* ============================================================================
   COMO USAR NA PRÁTICA (RESUMO DOS MÉTODOS):
   
   1. Instanciar para suas strings:
      StringHash hs(texto);
      StringHash hp(padrao);

   2. Pegar o hash da string inteira (de 0 até tamanho - 1):
      auto hash_padrao = hp.get(0, padrao.size() - 1);

   3. Comparar qualquer pedaço [l, r] do texto com o padrão em O(1):
      if (hs.get(l, r) == hash_padrao) { ... }
============================================================================ */


// exemplo string matching

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

static const ll p1 = 31, p2 = 37;
static const ll m1 = 1e9 + 33, m2 = 1e9 + 93;

ll n;
vector<ll> pref1, pref2;
vector<ll> pow1, pow2;

void StringHash(const string& s){
    n = s.size();
    pref1.assign(n+1, 0);
    pref2.assign(n+1, 0);
    pow1.assign(n+1, 1);
    pow2.assign(n+1, 1);

    for(ll i=0;i<n;i++){
        ll val = s[i] - 'a' + 1;

        pref1[i+1] = (pref1[i] * p1 + val)%m1;
        pref2[i+1] = (pref2[i] * p2 + val)%m2;

        pow1[i+1] = (pow1[i]*p1)%m1;
        pow2[i+1] = (pow2[i]*p2)%m2;
    }
}

pair<ll, ll> get(ll l, ll r){
    ll len = r-l+1;
    ll h1 = (pref1[r+1] - (pref1[l]*pow1[len])%m1 + m1)%m1;
    ll h2 = (pref2[r+1] - (pref2[l]*pow2[len])%m2 + m2)%m2;

    return {h1,h2};
}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    string a,b;
    cin>>a>>b;

    StringHash(b);

    pair<ll,ll> pattern = get(0,b.size()-1);

    StringHash(a);

    ll cont = 0;

    ll i = 0;
    ll j = b.size() - 1;

    if(b.size() > a.size()){
        cout<<0;
        return 0;
    }

    while(j < a.size()){
        if(get(i,j) == pattern){
            cont++;
        }
        i++;
        j++;
    }

    cout<<cont;

    return 0;
}
