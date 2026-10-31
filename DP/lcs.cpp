// Problema Clássico: LCS (Longest Common Subsequence)
// Dadas S1 e S2, tamanho da maior subsequência que aparece nas duas.
// Subsequência = caracteres em ordem, mas não precisam ser vizinhos.
// Estado: dp[i][j] | Complexidade: O(|S1| * |S2|)
// Teste do slide: S1="ABCDGH", S2="AEDFHR" -> 3 ("ADH")

#include<bits/stdc++.h>
using namespace std;

const int MAXS = 1e3 + 5;            // cobre |S1| e |S2|
int dp[MAXS][MAXS];                  // dp[i][j] = LCS de s1[i..] com s2[j..]
string s1, s2;

// ---------------------------------------------------------------
// Versão do slide (só o tamanho)
// ---------------------------------------------------------------
int solve(int i, int j){
    if(i==(int)s1.size() || j==(int)s2.size()){   // acabou uma das strings
        return 0;                                 // não sobra nada em comum
    }
    if(dp[i][j]!=-1){                // -1 = não calculado (valor real é >= 0)
        return dp[i][j];
    }

    if(s1[i]==s2[j]){                // caracteres iguais: entram na resposta
        int iguais = 1 + solve(i+1, j+1);         // avança nas duas strings
        return dp[i][j] = iguais;
    }

    // diferentes: descarta s1[i] OU descarta s2[j], fica com o melhor
    int diferentes = max(solve(i+1, j), solve(i, j+1));
    return dp[i][j] = diferentes;
}

// ---------------------------------------------------------------
// Versão com transição (só se o enunciado pedir a STRING)
// ---------------------------------------------------------------
// Mesma lógica, mas guarda de onde veio o melhor valor de cada estado.
int dp_str[MAXS][MAXS];
pair<int,int> transicao[MAXS][MAXS]; // próximo estado ótimo a partir de (i, j)

int solve_str(int i, int j){
    if(i==(int)s1.size() || j==(int)s2.size()){
        return 0;
    }
    if(dp_str[i][j]!=-1){
        return dp_str[i][j];
    }

    if(s1[i]==s2[j]){
        int iguais = 1 + solve_str(i+1, j+1);
        transicao[i][j] = {i+1, j+1};             // os dois avançam juntos
        return dp_str[i][j] = iguais;
    }

    int tira_s1 = solve_str(i+1, j);              // descarta s1[i]
    int tira_s2 = solve_str(i, j+1);              // descarta s2[j]

    if(tira_s1>=tira_s2){
        transicao[i][j] = {i+1, j};               // guarda qual descarte foi melhor
        return dp_str[i][j] = tira_s1;
    }
    else{
        transicao[i][j] = {i, j+1};
        return dp_str[i][j] = tira_s2;
    }
}

// Chamar DEPOIS de solve_str(0, 0): ele que preenche a transicao.
string retrieveLCS(){
    string ans = "";
    int i = 0;
    int j = 0;

    while(i<(int)s1.size() && j<(int)s2.size()){
        int prox_i = transicao[i][j].first;
        int prox_j = transicao[i][j].second;

        if(prox_i==i+1 && prox_j==j+1){   // os dois avançaram juntos = caracteres iguais
            ans += s1[i];                 // esse caractere faz parte da resposta
        }

        i = prox_i;                       // segue o caminho ótimo
        j = prox_j;
    }

    return ans;
}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>s1>>s2;                     // confira o formato de entrada no enunciado

    memset(dp, -1, sizeof(dp));      // obrigatório antes do solve
    cout<<solve(0, 0)<<"\n";         // só o tamanho

    // se o enunciado pedir a string, troque as duas linhas acima por:
    // memset(dp_str, -1, sizeof(dp_str));
    // cout<<solve_str(0, 0)<<"\n";
    // cout<<retrieveLCS()<<"\n";

    return 0;
}

// Erros comuns:
//   - esquecer o memset: resultado lixo
//   - dp menor que o tamanho das strings: estoura índice
//   - chamar retrieveLCS antes do solve_str: transicao vazia
//   - ler a string com getline quando a entrada é uma palavra por linha
