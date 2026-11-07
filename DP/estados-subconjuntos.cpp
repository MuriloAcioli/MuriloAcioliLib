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

/* ------------------------------------------------------------------ */
/* RECEITA PARA RESOLVER SOZINHO UMA DP EM SUBCONJUNTOS               */
/*                                                                    */
/* 1. RECONHECER: N pequeno (<= 20 ou 22) e o problema fala de        */
/*    "quais itens já foram usados / visitados / cobertos".           */
/* 2. ESTADO: mask = conjunto de itens já tratados (bit i = item i).  */
/* 3. VALOR: o que eu quero otimizar para esse conjunto?              */
/*    -> pergunte: UM número basta? Se duas formas de chegar no mesmo */
/*       mask deixam o futuro diferente, guarde mais informação       */
/*       (ex: par (grupos, soma do último grupo) no bin packing).     */
/* 4. BASE: dp[0] = estado do conjunto vazio; o resto = INF.          */
/* 5. TRANSIÇÃO: de mask, acrescento algo e vou para um mask MAIOR.   */
/*      - acrescento um item i:   mask | (1 << i)                     */
/*      - acrescento um conjunto: mask | outro_mask                   */
/* 6. ORDEM: como o novo estado é sempre maior, percorro os estados   */
/*    em ordem crescente e, quando chego em mask, ele já está pronto. */
/*      PADRÃO 1 (vitaminas): laço de fora nos ITENS, dentro nos      */
/*               estados. Cada item é lido uma vez da entrada.        */
/*      PADRÃO 2 (bin packing, TSP): laço de fora nos ESTADOS, dentro */
/*               nos itens (pulando os que já estão no mask).         */
/* 7. RESPOSTA: dp[(1 << n) - 1] (todos os bits ligados).             */
/* 8. CONFERIR: complexidade O(2^n * n) cabe? INF + custo estoura?    */
/*    Resposta impossível (INF) tratada?                              */
/*                                                                    */
/* ARMADILHAS QUE JÁ APARECERAM                                       */
/*  - memset com INF não funciona (byte a byte; só serve p/ 0 e -1).  */
/*    Use vector<ll> dp(tam, INF) ou fill.                            */
/*  - Não confundir o ÍNDICE do item (i, de 0 a n-1) com o NÚMERO da  */
/*    máscara (mask, de 0 a 2^n - 1). Laço de itens vai até n.        */
/*  - Antes de usar o item i, checar que o bit dele está desligado.   */
/*  - O estado final é (1 << n) - 1, e NÃO 1 << n (fora do vetor).    */
/*  - Para achar i a partir de 2^i: __builtin_ctz (ou ctzll).         */
/*    Não é preciso quando você já tem o i do laço.                   */
/*  - Se n >= 32, usar 1ll << i.                                      */
/* ------------------------------------------------------------------ */

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll, ll> pll;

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
 *
 * mask | (1 << i) = "o conjunto mask com o item i adicionado"
 *   (só faz sentido se o bit i estava desligado)
 *
 * Inverso de 1 << i:
 *   __builtin_ctz(x)   -> i, para x = 2^i (conta zeros à direita; x != 0)
 *   __lg(x)            -> índice do bit mais alto ligado (x != 0)
 */

/* ------------------------------------------------------------------ */
/* EXEMPLO 1: PROBLEMA DAS VITAMINAS  (PADRÃO 1: itens fora)          */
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

/* ------------------------------------------------------------------ */
/* EXEMPLO 2: MENOR NÚMERO DE GRUPOS COM SOMA <= X                    */
/*            (bin packing)   (PADRÃO 2: estados fora, itens dentro)  */
/*                                                                    */
/* PROBLEMA                                                           */
/*   Dados n itens com pesos w[0..n-1] e um limite x, dividir os      */
/*   itens no MENOR número de grupos, de modo que a soma dos pesos    */
/*   de cada grupo seja <= x. (n <= 20, e todo w[i] <= x)             */
/*                                                                    */
/*   Exemplo: n = 3, x = 6, w = {3, 2, 4}                             */
/*   Resposta: 2 grupos, por exemplo {2,4} e {3}.                     */
/*                                                                    */
/* POR QUE UM NÚMERO SÓ NÃO BASTA                                     */
/*   Se dp[mask] fosse só "menor nº de grupos", duas formas de        */
/*   arrumar o mesmo mask poderiam ter o mesmo nº de grupos mas       */
/*   deixar o ÚLTIMO grupo com cargas diferentes. Isso muda o que     */
/*   cabe depois. Então o valor da dp é um PAR:                       */
/*                                                                    */
/*      dp[mask] = (quantidade de grupos, soma do último grupo)       */
/*                                                                    */
/*   e queremos o MENOR par. O min de pair compara o first primeiro   */
/*   e depois o second, que é exatamente o que precisamos:           */
/*     - menos grupos é sempre melhor                                 */
/*     - com os mesmos grupos, último grupo mais vazio é melhor       */
/*                                                                    */
/* ESTADO    mask = itens já colocados em algum grupo                 */
/* BASE      dp[0] = {1, 0}  (um grupo aberto e vazio)                */
/* TRANSIÇÃO de mask, escolho um item i fora dele e o coloco:         */
/*             cabe no último grupo -> {grupos, ultimo + w[i]}        */
/*             não cabe             -> {grupos + 1, w[i]} (grupo novo)*/
/*           e guardo o menor par em mask | (1 << i)                  */
/* RESPOSTA  dp[(1 << n) - 1].first                                   */
/* COMPLEXIDADE  2^n estados * n itens = O(2^n * n)                   */
/*                                                                    */
/* SIMULAÇÃO (w = {3,2,4}, x = 6), cada estado = (grupos, ultimo):    */
/*   000 -> (1,0)                                                     */
/*   001 {3} (1,3)   010 {2} (1,2)   100 {4} (1,4)                    */
/*   011 {3,2} (1,5)                                                  */
/*   101 {3,4} -> (2,3)  (chegou (2,4) e (2,3); fica o menor)         */
/*   110 {2,4} (1,6)                                                  */
/*   111 -> (2,3)  => resposta 2                                      */
/*                                                                    */
/* ENTRADA                                                            */
/*   n x                                                              */
/*   w[0] w[1] ... w[n-1]                                             */
/*   ex: 3 6 / 3 2 4  -> saída 2                                      */
/* ------------------------------------------------------------------ */

void solve_bin_packing() {
    ll n;
    cin >> n;

    ll x; // limite de soma de cada grupo
    cin >> x;

    // w[i] = peso do item i. Itens indexados de 0 a n-1,
    // para bater com os bits da máscara (bit i = item i).
    vector<ll> w(n);
    for (ll i = 0; i < n; i++) {
        cin >> w[i];
    }

    // dp[mask] = {quantidade de grupos, soma do último grupo}
    // Tem 2^n posições (todos os subconjuntos). Começa tudo "impossível".
    vector<pll> dp(1 << n, {INF, INF});

    // Conjunto vazio: um grupo aberto, ainda sem nada dentro.
    dp[0] = {1, 0};

    // PADRÃO 2: laço de fora nos ESTADOS, em ordem crescente.
    // Quando chego em mask, todos os estados menores que levam até ele
    // já foram processados, então dp[mask] já está no valor final.
    for (ll mask = 0; mask < (1 << n); mask++) {

        // laço de dentro nos ITENS (0 até n-1, e NÃO até 2^n).
        // i é o índice do item, não o número de uma máscara.
        for (ll i = 0; i < n; i++) {

            // se o item i já está no conjunto, não dá para colocar de novo
            if (mask & (1 << i)) {
                continue;
            }

            // par que vai ser candidato para o estado mask + item i
            pll novo;

            if (dp[mask].second + w[i] <= x) {
                // cabe no último grupo: mesma quantidade de grupos,
                // o último grupo fica mais cheio
                novo = {dp[mask].first, dp[mask].second + w[i]};
            } else {
                // não cabe: fecha o grupo atual e abre um novo só com o item i
                novo = {dp[mask].first + 1, w[i]};
            }

            // estado seguinte = mask com o item i adicionado (sempre > mask)
            ll prox = mask | (1 << i);

            // guarda o menor par: menos grupos primeiro, depois último mais vazio
            dp[prox] = min(dp[prox], novo);
        }
    }

    // (1 << n) - 1 = todos os n bits ligados = todos os itens colocados.
    // Atenção: dp[1 << n] estaria fora do vetor.
    cout << dp[(1 << n) - 1].first << endl;
}

/*
 * Se algum w[i] puder ser maior que x, é impossível: o código acima
 * abriria um grupo que já nasce estourado. Nesse caso, checar antes
 * de rodar a DP e imprimir -1 (ou o que o enunciado pedir).
 */

int main() {
    // troque aqui para testar cada exemplo
    solve_vitamins();
    // solve_bin_packing();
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


/* ================================================================== */
/* RECEITA DE BOLO: CÓDIGOS-MOLDE PARA DP EM SUBCONJUNTOS             */
/*                                                                    */
/* COMO ESCOLHER O MOLDE                                              */
/*   MOLDE 1: tenho ITENS, cada um dá um CONJUNTO de coisas (mask),   */
/*            e quero cobrir/obter um conjunto alvo pelo menor custo. */
/*            (vitaminas)                                             */
/*   MOLDE 2: tenho itens e vou COLOCANDO UM POR VEZ, cada um no      */
/*            máximo uma vez, e o estado é "quais já coloquei".       */
/*            (bin packing, atribuição de tarefas)                    */
/*   MOLDE 3: a ORDEM importa (caminho/permutação), então o estado    */
/*            precisa saber também onde estou agora. (TSP)            */
/*                                                                    */
/* PERGUNTAS QUE DEFINEM O QUE PREENCHER (responda antes de codar)    */
/*   1. O que significa o bit i?              -> define a mask        */
/*   2. O que eu guardo em dp[mask]?          -> define o Valor       */
/*   3. Qual o valor do conjunto vazio?       -> define a base        */
/*   4. O que significa "impossível"?         -> define o INF         */
/*   5. Como eu saio de mask para um maior?   -> define a transição   */
/*   6. Qual estado é a resposta?             -> quase sempre cheio   */
/* ================================================================== */

// ------------------------------------------------------------------
// MOLDE 1: ITENS POR FORA (cada item traz um conjunto; cubra o alvo)
// Padrão das vitaminas. Complexidade O(n * 2^bits).
// ------------------------------------------------------------------
void molde_itens_por_fora() {
    int n;      // número de ITENS que vêm na entrada (sucos)
    int bits;   // [PREENCHER] número de ELEMENTOS do conjunto (vitaminas)
    cin >> n >> bits;

    int estados = 1 << bits;      // 2^bits subconjuntos possíveis
    int cheio = estados - 1;      // todos os bits ligados = "tenho tudo"

    // dp[m] = [PREENCHER] menor custo para ter exatamente o conjunto m
    //         (se o problema pedir outra coisa, troque o tipo e o min)
    vector<ll> dp(estados, INF);

    // [PREENCHER] valor do conjunto vazio (aqui: custar 0)
    dp[0] = 0;

    for (int i = 0; i < n; i++) {
        ll custo;
        cin >> custo;

        // [PREENCHER] monte a máscara deste item:
        // para cada elemento que o item contém, ligue o bit dele
        int item_mask = 0;
        // item_mask |= (1 << indice_do_elemento);

        // para cada estado em que eu poderia estar ANTES de pegar o item
        for (int j = 0; j < estados; j++) {
            if (dp[j] == INF) {
                continue; // estado inalcançável não gera nada
            }

            // [PREENCHER] como juntar: OU (|) se repetir elemento não conta
            // duas vezes. Se o problema fosse de somar, não seria |.
            int x = j | item_mask;

            // [PREENCHER] custo de ir de j para x
            dp[x] = min(dp[x], dp[j] + custo);
        }
    }

    // [PREENCHER] estado final: normalmente "todos os bits ligados"
    if (dp[cheio] == INF) {
        cout << -1 << endl;
    } else {
        cout << dp[cheio] << endl;
    }
}

// ------------------------------------------------------------------
// MOLDE 2: ESTADOS POR FORA (coloco um item por vez, cada um 1 vez)
// Padrão do bin packing. Complexidade O(2^n * n).
// ------------------------------------------------------------------
void molde_estados_por_fora() {
    int n;
    cin >> n;

    // [PREENCHER] leia os dados de cada item, indexados de 0 a n-1
    // (bit i da máscara = item i). Ex: vector<ll> w(n);
    vector<ll> w(n);
    for (int i = 0; i < n; i++) {
        cin >> w[i];
    }

    // [PREENCHER] tipo do valor da dp.
    //   um número só basta?  -> ll
    //   preciso de mais info? -> pll (par). O min de pair compara o
    //   first e depois o second, então coloque primeiro o que importa mais.
    using Valor = pll;
    Valor impossivel = {INF, INF};

    vector<Valor> dp(1 << n, impossivel);

    // [PREENCHER] valor do conjunto vazio (aqui: 1 grupo aberto, vazio)
    dp[0] = {1, 0};

    // laço de fora nos ESTADOS, em ordem crescente: quando chego em mask,
    // todos os estados menores que levam até ele já foram processados
    for (int mask = 0; mask < (1 << n); mask++) {

        if (dp[mask] == impossivel) {
            continue; // não dá para chegar aqui, não gera nada
        }

        // laço de dentro nos ITENS: 0 até n-1 (NÃO até 2^n)
        for (int i = 0; i < n; i++) {

            // item já colocado: não pode entrar de novo
            if (mask & (1 << i)) {
                continue;
            }

            // [PREENCHER] o que acontece ao colocar o item i no estado mask?
            // Calcule o Valor do estado novo a partir de dp[mask] e dos
            // dados do item i. Pergunta guia: "colocar o item i custa/muda
            // o quê, e depende de algo além de mask?"
            Valor novo = dp[mask];
            // ... altere 'novo' aqui ...

            // estado seguinte = mask com o item i (sempre maior que mask)
            int prox = mask | (1 << i);

            // [PREENCHER] min ou max, dependendo se é minimizar ou maximizar
            dp[prox] = min(dp[prox], novo);
        }
    }

    // [PREENCHER] resposta: dp do estado com todos os itens colocados
    cout << dp[(1 << n) - 1].first << endl;
}

// ------------------------------------------------------------------
// MOLDE 3: A ORDEM IMPORTA (caminho/permutação): dp[mask][last]
// Padrão do TSP. Complexidade O(2^n * n^2).
// ------------------------------------------------------------------
void molde_com_ultimo() {
    int n;
    cin >> n;

    // [PREENCHER] custo de ir de i para j (matriz n x n)
    vector<vector<ll>> C(n, vector<ll>(n));
    for (int i = 0; i





//---------------------
//----RECURSIVO---------
//----------------------


//MOLDE 1

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll INF = 1e18;

int n;
int bits = 3;                 // [PREENCHER] número de elementos (vitaminas)
int cheio;                    // todos os bits ligados
vector<int> item_mask;        // item_mask[i] = conjunto que o item i traz
vector<ll> item_cost;         // item_cost[i] = custo do item i
vector<ll> memo;              // memo[mask] = custo mínimo para completar; -1 = não calculado

ll solve(int mask) {

    // BASE: já tenho tudo, não falta custo nenhum
    // [PREENCHER] valor de "não falta nada" (aqui: 0)
    if (mask == cheio) {
        return 0;
    }

    // MEMOIZAÇÃO
    if (memo[mask] != -1) {
        return memo[mask];
    }

    // [PREENCHER] valor neutro de quem minimiza: INF
    ll ans = INF;

    // tento cada item como o PRÓXIMO a ser comprado
    for (int i = 0; i < n; i++) {

        // [PREENCHER] como juntar: OU (vitamina repetida não conta duas vezes)
        int prox = mask | item_mask[i];

        // se o item não acrescenta nada, comprar não ajuda (e geraria ciclo
        // na recursão, pois voltaria para o mesmo estado)
        if (prox == mask) {
            continue;
        }

        ll sub = solve(prox);

        // se do estado seguinte é impossível terminar, não use este caminho
        if (sub == INF) {
            continue;
        }

        // [PREENCHER] combinar: custo do item + o que falta depois
        ans = min(ans, item_cost[i] + sub);
    }

    memo[mask] = ans;
    return ans;
}

int main() {
    cin >> n;

    cheio = (1 << bits) - 1;
    item_mask.resize(n);
    item_cost.resize(n);

    for (int i = 0; i < n; i++) {
        string juice;
        cin >> item_cost[i] >> juice;

        int mask = 0;
        for (char c : juice) {
            mask |= 1 << (c - 'A');
        }
        item_mask[i] = mask;
    }

    memo.assign(1 << bits, -1);

    ll resp = solve(0);

    if (resp == INF) {
        cout << -1 << endl;
    } else {
        cout << resp << endl;
    }

    return 0;
}
        


//MOLDE 2
int n;
vector<ll> memo; // memo[mask] = resposta do que FALTA a partir de mask; -1 = ainda não calculado

ll solve(int mask) {

    // BASE: todos os itens já foram colocados, não falta nada.
    // [PREENCHER] valor de "não falta nada":
    //   contar formas -> 1  |  somar custo -> 0  |  existência -> true/1
    if (mask == (1 << n) - 1) {
        return 1;
    }

    // MEMOIZAÇÃO: se já calculei este estado, reaproveito
    if (memo[mask] != -1) {
        return memo[mask];
    }

    // [PREENCHER] valor neutro de quem acumula:
    //   contar/somar -> 0  |  minimizar -> INF  |  maximizar -> -INF
    ll ans = 0;

    // Quem é o próximo a ser tratado?
    //   se a ordem dos itens é fixa (um por vez), o próximo é
    //   __builtin_popcount(mask), pois essa é a quantidade já tratada.
    //   se qualquer item pode vir agora, tente todos os i fora de mask.
    for (int i = 0; i < n; i++) {

        // item já usado: não repete
        if (mask & (1 << i)) {
            continue;
        }

        // [PREENCHER] condição para este i ser permitido neste estado.
        // Se não for permitido, pule com continue.

        // vou para o estado maior e pergunto: "do jeito que ficou, o que falta?"
        ll sub = solve(mask | (1 << i));

        // [PREENCHER] como combinar:
        //   contar formas -> ans += sub
        //   minimizar     -> ans = min(ans, sub + custo)
        //   maximizar     -> ans = max(ans, sub + ganho)
        ans += sub;
    }

    memo[mask] = ans;
    return ans;
}

int main() {
    cin >> n;
    memo.assign(1 << n, -1); // -1 funciona como "não calculado"
    cout << solve(0) << endl; // começo no conjunto vazio
    return 0;
}



//MOLDE 3



ll memo[20][1 << 20]; // memo[last][mask]; começa com -1

ll solve(int last, int mask) {
    if (mask == (1 << n) - 1) {
        return 0; // [PREENCHER] custo de terminar (ex: voltar ao início)
    }
    if (memo[last][mask] != -1) {
        return memo[last][mask];
    }

    ll ans = INF;

    for (int prox = 0; prox < n; prox++) {
        if (mask & (1 << prox)) {
            continue;
        }
        ans = min(ans, C[last][prox] + solve(prox, mask | (1 << prox)));
    }


    // subconjuntos

    
    for(ll sub = mask; sub > 0; sub = (sub-1)&mask){
        ans = max(ans, soma[sub] + solve(mask^sub));
    }


    memo[last][mask] = ans;
    return ans;
}
