/*
 * ANOTAÇÃO: DP quando o estado depende de um subconjunto
 * (Seletiva Aula 6 - DP com bitmasks)
 *
 * IDEIA CENTRAL
 *  - Utilizada quando o estado depende de um subconjunto dos elementos.
 *  - Um conjunto de N elementos possui 2^N subconjuntos.
 *  - Cada subconjunto vira um número (a bitmask): 1 = incluso, 0 = não incluso.
 *  - Complexidade típica: O(2^N * N).
 *  - Útil para N <= 22.
 *  - Dá para representar conjuntos de até 64 elementos (long long),
 *    mas a DP só é viável para N pequeno.
 *
 * EXEMPLO COM {A, B, C} (nesta anotação: A = bit 0, B = bit 1, C = bit 2)
 *      {}      000  0        {A}     001  1
 *      {B}     010  2        {A,B}   011  3
 *      {C}     100  4        {A,C}   101  5
 *      {B,C}   110  6        {A,B,C} 111  7
 *
 * APLICAÇÕES
 *  - Qual a melhor forma de escolher determinado subconjunto?
 *  - Qual o custo mínimo de visitar/tomar exatamente esses elementos?
 *  - Qual o emparelhamento ótimo entre posições e tarefas?
 */

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// "Impossível de alcançar". 1e18 cabe em long long e INF + cost não estoura.
const ll INF = 1e18;

/* ------------------------------------------------------------------ */
/* OPERAÇÕES BÁSICAS DE BITMASK                                       */
/* O bit 0 é o mais à direita. 1 << i cria um número só com o bit i.  */
/* Se i >= 32, usar 1ll << i para não dar overflow.                   */
/* ------------------------------------------------------------------ */

// checa se o i-ésimo bit está aceso (& dá 1 só onde os dois são 1)
bool has_bit(int mask, int i) {
    if (mask & (1 << i)) {
        return true;
    }
    return false;
}

// liga o i-ésimo bit (| liga; se já estava ligado, continua ligado)
int set_bit(int mask, int i) {
    return mask | (1 << i);
}

// desliga o i-ésimo bit (~ inverte todos os bits, então & zera só o bit i)
int clear_bit(int mask, int i) {
    return mask & ~(1 << i);
}

// flipa o i-ésimo bit (^ inverte onde o outro número tem 1)
int flip_bit(int mask, int i) {
    return mask ^ (1 << i);
}

/*
 * Cada shift left multiplica o número por 2; cada shift right divide por 2.
 *   1 << 3 = 8   (2^3)
 *   (1 << 3) - 1 = 7 = 111  -> todos os 3 bits ligados (conjunto completo)
 */

/* ------------------------------------------------------------------ */
/* EXEMPLO: PROBLEMA DAS VITAMINAS                                    */
/*                                                                    */
/* n sucos, cada um com preço e um conjunto de vitaminas (A, B, C).   */
/* Menor preço total para obter as três? (n <= 1e6)                   */
/*                                                                    */
/* Estado: cada bit ligado = uma vitamina consumida.                  */
/* dp[m] = menor custo para ter exatamente o conjunto m.              */
/* Resposta: dp[7] (estado 111). Se for INF, imprime -1.              */
/* Complexidade: O(2^BITS * N), aqui 8 * N.                           */
/* ------------------------------------------------------------------ */

// Transforma "CA" em máscara: A -> 001, B -> 010, C -> 100
//   "A" -> 1 | "CA" -> 5 (101) | "ABC" -> 7 (111)
// A ordem escolhida não muda a resposta, desde que seja a mesma no código todo.
int juice_to_mask(const string& juice) {
    int mask = 0;

    for (char vitamin : juice) {
        if (vitamin == 'A') {
            mask |= 1;
        } else if (vitamin == 'B') {
            mask |= 2;
        } else if (vitamin == 'C') {
            mask |= 4;
        }
    }

    return mask;
}

// TRANSIÇÃO: para cada estado j em que eu poderia estar ANTES de comprar
// o suco, vejo onde paro DEPOIS (j | mask) e se o custo melhora.
//
// Usa | e não +, porque vitamina repetida não conta duas vezes:
//   j = 101 {A,C}, mask = 001 {A}  ->  x = 101 (continua {A,C})
void process_juice(vector<ll>& dp, int mask, ll cost) {
    for (int j = 0; j < 8; j++) {
        int x = j | mask;
        dp[x] = min(dp[x], dp[j] + cost);
    }
}

void solve_vitamins() {
    int n;
    cin >> n;

    // 8 estados (2^3), todos "impossíveis" no início.
    // ATENÇÃO: não usar memset com INF. Ele preenche byte a byte e só
    // funciona para 0 e -1. Usar o construtor do vector ou fill.
    vector<ll> dp(8, INF);

    // Conjunto vazio custa 0.
    dp[0] = 0;

    for (int i = 0; i < n; i++) {
        ll cost;
        string juice;
        cin >> cost >> juice;

        process_juice(dp, juice_to_mask(juice), cost);
    }

    // dp[7] = estado 111 = {A, B, C}
    if (dp[7] == INF) {
        cout << -1 << endl;
    } else {
        cout << dp[7] << endl;
    }
}

/*
 * TESTE (exemplo 1), saída esperada: 13  (sucos "9 BC" + "4 A")
 *   5
 *   10 A
 *   9 BC
 *   11 CA
 *   4 A
 *   5 B
 */

/* ------------------------------------------------------------------ */
/* GENERALIZAÇÃO: N elementos em vez de 3 vitaminas                   */
/*                                                                    */
/*   número de estados : 1 << N                                       */
/*   estado final      : (1 << N) - 1  (todos os bits ligados)        */
/*   transição         : x = j | mask, com j indo de 0 até (1 << N)-1 */
/* ------------------------------------------------------------------ */

// items[i] = {mask do item, custo do item}
// Retorna o menor custo para cobrir todos os N elementos, ou -1.
ll min_cost_cover(int n_elements, const vector<pair<int, ll>>& items) {
    int total_states = 1 << n_elements;
    int full = total_states - 1;

    vector<ll> dp(total_states, INF);
    dp[0] = 0;

    for (const auto& item : items) {
        int mask = item.first;
        ll cost = item.second;

        for (int j = 0; j < total_states; j++) {
            int x = j | mask;
            dp[x] = min(dp[x], dp[j] + cost);
        }
    }

    if (dp[full] == INF) {
        return -1;
    }
    return dp[full];
}

int main() {
    solve_vitamins();
    return 0;
}


//minha versao


#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll inf = 1e18;

int convert(string& s){

    int mask = 0;

    for(char c : s){
        if(c=='A'){
            mask |= 4;
        }
        if(c=='B'){
            mask |= 2;
        }
        if(c=='C'){
            mask |= 1;
        }
    }

    return mask;

}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    vector<ll> dp(8, inf);

    int n;
    cin>>n;

    dp[0] = 0;

    for(int i=0;i<n;i++){

        ll price;
        cin>>price;

        string juice;
        cin>>juice;

        int mask = convert(juice);

        for(int j=0;j<8;j++){
            int aux = j | mask;
            dp[aux] = min(dp[aux], dp[j]+price);
        }

    }

    if(dp[7]==inf){
        cout<<-1;
    }
    else{
        cout<<dp[7];
    }

    return 0;
}
