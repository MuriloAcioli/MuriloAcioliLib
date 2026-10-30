// Problema Clássico: DP com probabilidade (Pou)

// Pou precisa pular N plataformas. De uma plataforma i, só pode
// ir para a i+1. A cada jogada, com probabilidade 1/k ele tem azar
// e continua na mesma plataforma. Qual a quantidade esperada de
// jogadas para terminar?

// Ideia: dp(i) = quantidade esperada de jogadas estando na plataforma i
// Caso base: dp(n) = 0 (já terminou, não precisa jogar mais)

// Olhando só a PRIMEIRA jogada a partir de i:
//   - ela custa 1, acontecendo o que acontecer
//   - com prob 1/k: azar, volta ao mesmo ponto, faltam dp(i)
//   - com prob 1-1/k: avança, faltam dp(i+1)
//
// dp(i) = 1 + (1/k)*dp(i) + (1 - 1/k)*dp(i+1)
//
// Problema: dp(i) aparece dos dois lados (self loop), a recursão
// chamaria solve(i) dentro de solve(i) e nunca terminaria.
// Solução: isolar dp(i) com álgebra.
//
// dp(i) - (1/k)*dp(i) = 1 + (1 - 1/k)*dp(i+1)
// (k-1)/k * dp(i)     = 1 + (k-1)/k * dp(i+1)
// dp(i) = k/(k-1) + dp(i+1)
//
// Interpretação: k/(k-1) é a média de jogadas para passar UMA
// plataforma (distribuição geométrica, chance de sucesso (k-1)/k
// implica 1/q = k/(k-1) tentativas em média).
// Médias se somam, então dp(i) = (n - i) * k/(k-1)
//
// Atenção: o slide mostra "*" no código, mas o certo é "+".
// Código:

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;
double dp[MAXN];
int n, k;

double solve(int i){
    if(i==n){
        return 0;
    }
    if(dp[i]>=0){
        return dp[i];
    }
    double resp = (1.0*k)/(k-1) + solve(i+1);
    dp[i] = resp;
    return resp;
}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>n>>k;

    for(int i=0;i<=n;i++){
        dp[i] = -1;
    }

    // ajustar a precisão conforme o enunciado pedir
    cout<<fixed<<setprecision(6)<<solve(0);

    return 0;
}

// Conferência: n=1, k=2 deve dar 2.0 | n=3, k=3 deve dar 4.5
// Também funciona sem DP: (n * k) / (k - 1.0)
