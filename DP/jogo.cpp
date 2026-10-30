// Problema Clássico: DP em Jogos (Digits Duel)

// Na mesa estão os números 2, 3, ..., N+1. Cada jogador remove um
// subconjunto não vazio cujo MDC seja > 1. Depois, os números que
// sobraram são renomeados para 2, 3, 4, ... Quem não consegue
// jogar perde. Mastermei começa. Quem vence?

// Observação 1: por causa da renomeação, só importa QUANTOS números
// restam, não quais. O estado do jogo é um número só: dp[i].
//
// Observação 2: o máximo que dá pra remover é pegar todos os pares
// (MDC >= 2), são floor((i+1)/2) números. E dá pra remover
// qualquer quantidade j entre 1 e esse máximo, pegando j pares.
// Transição: i vai para i - j, com 1 <= j <= floor((i+1)/2)
//
// Definição de estados (1 = vencedor, 0 = perdedor):
//   dp[0] = 0, mesa vazia, quem está na vez não joga e perde
//   vencedor = existe jogada que leva o adversário a um perdedor
//   perdedor = todas as jogadas levam o adversário a um vencedor
//
// Fórmula compacta: dp[i] = 1 - min(dp[i-j])
//   se algum dp[i-j] é 0, o min é 0 e dp[i] = 1
//   se todos são 1, o min é 1 e dp[i] = 0
//
// Testando à mão: dp = 0, 1, 0, 1, 1, ...
//
// Otimização: testar todo j seria O(n²). Mas só quero saber se
// existe um 0 na janela [i - floor((i+1)/2), i-1]. Basta guardar a
// posição do último perdedor e ver se ele cai dentro da janela.
// Agora cada i custa O(1).
//
// Como são T casos de teste, precalculo a tabela uma vez só.
// Código:

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;
int dp[MAXN];

void precalcula(){
    int ultimo_perdedor = 0;
    dp[0] = 0;
    for(int i=1;i<MAXN;i++){
        int menor_destino = i - (i+1)/2;
        if(ultimo_perdedor>=menor_destino){
            dp[i] = 1;
        }
        else{
            dp[i] = 0;
            ultimo_perdedor = i;
        }
    }
}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    precalcula();

    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        if(dp[n]==1){
            cout<<"mastermei\n";
        }
        else{
            cout<<"the greatest\n";
        }
    }

    return 0;
}

// Curiosidade: os estados perdedores saem 0, 2, 6, 14, 30, ...
// ou seja, 2^k - 2. Dá pra resolver sem DP só checando se N tem
// essa forma, mas a DP serve de teste pra essa conclusão.
