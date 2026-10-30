// DP com 2 estados

// Ideia: às vezes só o índice i não basta pra decidir o próximo passo.
// Preciso lembrar mais UMA coisa do passado. Essa coisa vira o segundo
// estado da dp.
//
// Pergunta pra achar o 2º estado:
//   "o que eu preciso saber do que já fiz pra decidir o próximo passo?"
//
//   Kadane   -> já comecei o subarray?          (2 valores: sim/não)
//   Vacation -> o que fiz no dia anterior?       (3 valores + "nada")
//
// Tamanho da dp = (valores do 1º estado) * (valores do 2º estado)
// Custo total   = quantidade de estados * custo de cada transição
//
// Regra do memo: cada estado (i, x) é calculado UMA vez só.
// Cuidado: o tamanho do 2º eixo tem que cobrir TODOS os valores que ele
// pode assumir (erro clássico: dp[maxn][3] e usar o índice 3).


// ---------------------------------------------------------------
// Exemplo 1: Kadane (slide) - maior soma de subarray contíguo
// ---------------------------------------------------------------
// Estado: dp[i][comecei]
//   i       = posição atual no array
//   comecei = 0 ainda não abri o subarray, 1 já estou dentro dele
//
// solve(i, comecei) = maior soma possível de i em diante.
//
// Se comecei = 0: pego v[i] (abro aqui, vou pra comecei=1)
//                 ou ignoro v[i] e abro mais pra frente (continua 0)
// Se comecei = 1: pego v[i] (continuo dentro)
//                 ou paro aqui (soma 0 e fecho o subarray)
//
// Caso base (i == n):
//   comecei = 1 -> 0       (fechei, nada mais a somar)
//   comecei = 0 -> -INF    (nunca abri, subarray vazio é inválido)
//
// Teste: [-2,1,-3,4,-1,2,1,-5,4] deve dar 6

#include<bits/stdc++.h>
using namespace std;

const int INF = 1e9;
const int MAXN = 1e6 + 5;
const int NAO_CALCULADO = INT_MIN;

int dp[MAXN][2];
int n;
vector<int> v;

int solve(int i, bool comecei){
    if(i==n){
        if(!comecei){
            return -INF;
        }
        return 0;
    }
    if(dp[i][comecei]!=NAO_CALCULADO){
        return dp[i][comecei];
    }

    int peguei = v[i] + solve(i+1, 1);

    if(!comecei){
        int ignorei = solve(i+1, 0);
        dp[i][comecei] = max(peguei, ignorei);
    }
    else{
        int parei = 0;
        dp[i][comecei] = max(peguei, parei);
    }
    return dp[i][comecei];
}

// Versão comprimida (a do slide com curr e answ):
// o estado comecei=1 vira uma variável só.
//   curr = melhor soma de um subarray que TERMINA em i
//   answ = melhor curr visto até agora
//
// int kadane(int n, vector<int>& v){
//     int answ = v[0];
//     int curr = v[0];
//     for(int i=1;i<n;i++){
//         curr = max(v[i], curr + v[i]);   // recomeço em i OU estendo
//         answ = max(answ, curr);
//     }
//     return answ;
// }
//
// Por que dá pra comprimir: no Kadane, o 2º estado só diz "estou dentro
// ou não", e a melhor decisão dentro já resume tudo em curr. No Vacation
// isso NÃO dá, porque a restrição (não repetir a atividade) exige lembrar
// QUAL foi a atividade de ontem.


// ---------------------------------------------------------------
// Exemplo 2: Vacation (AtCoder) - maximizar felicidade em N dias
// ---------------------------------------------------------------
// Cada dia escolho uma de 3 atividades (a, b, c), cada uma com um valor.
// Não posso fazer a mesma atividade em dois dias seguidos.
//
// Estado: dp[i][ult]
//   i   = dia atual
//   ult = qual atividade fiz no dia anterior
//
// solve(i, ult) = maior felicidade do dia i em diante.
//
// Transição: tento as 3 atividades, menos a ult.
//   dp[i][ult] = max sobre a != ult de ( v[i][a] + solve(i+1, a) )
//
// Caso base: i == n -> 0 (acabaram os dias)
//
// Uso o índice 3 pra dizer "ainda não fiz nada" (1º dia).
// Por isso o 2º eixo tem tamanho 4.
//
// Teste: 3 dias: (10 40 70) (20 50 80) (30 60 90) deve dar 210
//
// Minha versão (laço sobre as 3 atividades, base em i == n):

const ll maxn2 = 1e5 + 5;
ll vv[maxn2][3];
ll dp2[maxn2][4];
ll nn;

ll solve2(ll i, ll ult){
    if(i==nn){
        return 0;
    }
    if(dp2[i][ult]!=-1){
        return dp2[i][ult];
    }

    ll melhor = 0;
    for(ll a=0;a<3;a++){
        if(a!=ult){
            melhor = max(melhor, vv[i][a] + solve2(i+1, a));
        }
    }

    dp2[i][ult] = melhor;
    return melhor;
}
// chamada: memset(dp2, -1, sizeof(dp2)); solve2(0, 3);


// Versão do aluno (escrevi cada caso à mão): 
// atv = 0 nada | 1 fez atividade 0 | 2 fez atividade 1 | 3 fez atividade 2
// -> o atv vai até 3, então o dp precisa ter 4 colunas.
// -> a base é o último dia (i == n-1), onde cada atv tem seu max de 2.

typedef long long ll;

const ll maxn = 1e5 + 5;

vector<vector<ll>> v2(maxn);
ll dp3[maxn][4];            // [4] e não [3], porque atv chega a 3
ll n3;

ll solve3(ll i, ll atv = 0){

    ll op1=0, op2=0, op3=0;

    if(dp3[i][atv]!=-1){
        return dp3[i][atv];
    }

    // último dia: só escolho a melhor atividade permitida
    if(i==(n3-1) && atv==1){
        return max(v2[i][1], v2[i][2]);
    }
    else if(i==(n3-1) && atv==2){
        return max(v2[i][0], v2[i][2]);
    }
    else if(i==(n3-1) && atv==3){
        return max(v2[i][0], v2[i][1]);
    }
    else if(i==(n3-1)){
        return max({v2[i][0], v2[i][1], v2[i][2]});
    }

    if(atv!=1){
        op1 = v2[i][0] + solve3(i+1, 1);
    }
    if(atv!=2){
        op2 = v2[i][1] + solve3(i+1, 2);
    }
    if(atv!=3){
        op3 = v2[i][2] + solve3(i+1, 3);
    }
    dp3[i][atv] = max({op1,op2,op3});
    return dp3[i][atv];
}
// chamada: memset(dp3, -1, sizeof(dp3)); solve3(0);


// ---------------------------------------------------------------
// Comparando as duas versões do Vacation
// ---------------------------------------------------------------
// Mesma ideia, mesma complexidade O(n * 4 * 3).
// A minha usa laço e base em i == n  -> menos código, menos casos.
// A do aluno escreve cada caso       -> funciona, mas se fossem 10
//   atividades viraria um copia-e-cola enorme.
// Regra: se a transição é "tente todas as opções menos uma", use laço.
