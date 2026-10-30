// Problema Clássico: Knapsack (mochila 0/1)
// N itens (peso w, valor v), mochila com capacidade W.
// Maximizar a soma dos valores sem passar de W. Cada item: pega ou não pega.
// Estado: dp[i][cap] | Complexidade: O(N * W)
// Teste do slide: w=[3,4,2,6], v=[4,5,3,7], W=7 -> 9

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXN = 1e3 + 5;            // cobre N
const int MAXW = 1e4 + 5;            // cobre W (cap vai de 0 a W, por isso o +5)
ll dp[MAXN][MAXW];                   // dp[i][cap] = melhor valor dos itens i..n-1 com cap de sobra
vector<ll> v, w;

ll solve(int i, int cap){
    if(i==(int)v.size()){            // caso base: acabaram os itens
        return 0;                    // nada mais a ganhar
    }
    if(dp[i][cap]!=-1){              // -1 = não calculado (valor real nunca é negativo)
        return dp[i][cap];           // estado já visto: só consulta
    }

    ll nao_pega = solve(i+1, cap);   // ignora o item: cap não muda
    ll pega = 0;                     // começa em 0: se não couber, nunca ganha o max

    if(cap>=w[i]){                   // só pega se couber (cabe exatamente também vale)
        pega = v[i] + solve(i+1, cap - w[i]);   // ganha o valor, gasta o peso
    }

    return dp[i][cap] = max(nao_pega, pega);    // guarda e devolve a melhor opção
}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, W;
    cin>>n>>W;

    w.resize(n);
    v.resize(n);
    for(int i=0;i<n;i++){
        cin>>w[i]>>v[i];             // confira a ordem no enunciado (AtCoder: peso primeiro)
    }

    memset(dp, -1, sizeof(dp));      // obrigatório antes do solve

    cout<<solve(0, W);               // começa no item 0 com a mochila inteira livre

    return 0;
}

// Erros comuns:
//   - int no valor (v vai até 1e9 no AtCoder): usar ll
//   - dp menor que N ou W do enunciado: estoura memória/índice
//   - esquecer o memset: resultado lixo
//   - N=100, W=1e5: dp de ll ocupa ~80 MB, conferir o limite
