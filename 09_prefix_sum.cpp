#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== PREFIX SUM E VARIAÇÕES =====================
// ideia central: pré-computar em O(N) para responder consultas de
// intervalo em O(1). funciona com qualquer operação que tenha INVERSA
// (soma/subtração, xor/xor, contagem). max, min e gcd NÃO têm inversa.
// IMPORTANTE: só serve quando o vetor NÃO muda entre as consultas.
// se tiver atualizações no meio -> BIT (Fenwick) ou segment tree

int main(){
    int N = 8;
    vector<int> v = {1, 3, 5, 7, 2, 4, 6, 8};

    //-----prefix sum básico (0-indexado, tamanho N+1)-----
    //psum[i] = soma dos i primeiros elementos = v[0] + ... + v[i-1]
    //psum[0] = 0 (soma de nada) -> evita tratar o caso l = 0 separado
    vector<ll> psum(N + 1, 0);
    for(int i = 0; i < N; i++){          // O(N)
        psum[i + 1] = psum[i] + v[i];
    }
    //soma do intervalo [l, r] (ambos inclusos)
    int l = 2, r = 5;
    ll soma = psum[r + 1] - psum[l];     // 5+7+2+4 = 18   O(1)
    //tipo ll no vetor de somas: evita overflow mesmo com v de int
    //ATENÇÃO: o for precisa de ';' e não ',' -> for(int i = 0; i < N; i++)

    //-----versão 1-indexada (mais comum em CP)-----
    //lê o vetor em v1[1..N], e psum1[0] = 0
    vector<ll> v1(N + 1), p1(N + 1, 0);
    for(int i = 1; i <= N; i++){
        v1[i] = v[i - 1];
        p1[i] = p1[i - 1] + v1[i];
    }
    ll soma1 = p1[5] - p1[2 - 1];        // soma de [2, 5] 1-indexado
    //fórmula: p[r] - p[l-1]

    //-----suffix sum-----
    //suf[i] = soma de v[i..N-1]
    vector<ll> suf(N + 1, 0);
    for(int i = N - 1; i >= 0; i--) suf[i] = suf[i + 1] + v[i];
    //soma total = psum[N] = suf[0]

    //-----índice de equilíbrio-----
    //posição i onde soma à esquerda == soma à direita
    for(int i = 0; i < N; i++){
        ll esq = psum[i];                // soma de v[0..i-1]
        ll dir = suf[i + 1];             // soma de v[i+1..N-1]
        if(esq == dir) cout << "equilibrio em " << i << "\n";
    }

    //-----média de um intervalo-----
    double media = (double)(psum[r + 1] - psum[l]) / (r - l + 1);

    //-----prefix XOR-----
    //xor tem inversa: a ^ a = 0, então xor "desfaz" o xor
    vector<int> px(N + 1, 0);
    for(int i = 0; i < N; i++) px[i + 1] = px[i] ^ v[i];
    int xr = px[r + 1] ^ px[l];          // xor do intervalo [l, r]   O(1)
    //mesma estrutura do prefix sum, trocando + e - por ^
    //(o mesmo vale para prefix and/or? NÃO: sem inversa, usar outra técnica)

    //-----prefix de contagem (frequência de um valor / letra)-----
    //quantas vezes cada letra aparece em cada intervalo da string
    string s = "abracadabra";
    int n = s.size();
    vector<vector<int> > cnt(26, vector<int>(n + 1, 0));
    for(int i = 0; i < n; i++){
        for(int c = 0; c < 26; c++) cnt[c][i + 1] = cnt[c][i];
        cnt[s[i] - 'a'][i + 1]++;
    }
    int qa = cnt['a' - 'a'][7] - cnt['a' - 'a'][2];   // 'a' em s[2..6]
    //memória O(26 * N). para um valor só: prefix de 0/1 (v[i]==x)
    //usos: contar elementos que satisfazem uma condição no intervalo
    vector<int> par(N + 1, 0);
    for(int i = 0; i < N; i++) par[i + 1] = par[i] + (v[i] % 2 == 0);
    int qtd_pares = par[r + 1] - par[l];

    //-----prefix sum 2D (matriz)-----
    int R = 3, C = 4;
    vector<vector<int> > a = {{1,2,3,4},{5,6,7,8},{9,10,11,12}};
    vector<vector<ll> > P(R + 1, vector<ll>(C + 1, 0));
    for(int i = 0; i < R; i++){
        for(int j = 0; j < C; j++){
            //inclusão-exclusão: soma o de cima e o da esquerda,
            //e tira o canto que foi contado duas vezes
            P[i+1][j+1] = a[i][j] + P[i][j+1] + P[i+1][j] - P[i][j];
        }
    }
    //soma do retângulo (r1,c1) até (r2,c2), todos inclusos   O(1)
    int r1 = 1, c1 = 1, r2 = 2, c2 = 3;
    ll somaRet = P[r2+1][c2+1] - P[r1][c2+1] - P[r2+1][c1] + P[r1][c1];
    //= 6+7+8+10+11+12 = 54

    //-----difference array (atualização em intervalo)-----
    //problema inverso: várias operações "some x em [l, r]" e só no
    //final olhar o vetor. cada update vira O(1)
    vector<ll> d(N + 1, 0);
    auto update = [&](int L, int R_, ll x){
        d[L] += x;
        d[R_ + 1] -= x;                  // desfaz o efeito depois de R
    };
    update(1, 4, 10);
    update(3, 6, 5);
    //reconstruir = prefix sum do d
    vector<ll> res(N);
    ll acc = 0;
    for(int i = 0; i < N; i++){
        acc += d[i];
        res[i] = acc;                    // res = {0,10,10,15,15,5,5,0}
    }
    //d é o inverso do prefix sum: d[i] = v[i] - v[i-1]
    //para partir de um vetor existente: d[0] = v[0]; d[i] = v[i] - v[i-1]
    //uso clássico: sweep line (eventos de entrada e saída),
    //quantos intervalos cobrem cada ponto, reservas, etc.

    //-----difference array 2D-----
    //somar x num retângulo em O(1)
    vector<vector<ll> > D(R + 1, vector<ll>(C + 1, 0));
    auto upd2 = [&](int ra, int ca, int rb, int cb, ll x){
        D[ra][ca] += x;
        D[ra][cb + 1] -= x;
        D[rb + 1][ca] -= x;
        D[rb + 1][cb + 1] += x;
    };
    upd2(0, 0, 1, 1, 7);
    //no final: aplicar prefix sum 2D em D para obter a matriz resultante

    //-----contar subarrays com soma == K (prefix + hash)-----
    //soma[l..r] = P[r+1] - P[l] == K  ->  P[l] == P[r+1] - K
    //percorrendo da esquerda p/ direita, conta quantos prefixos
    //anteriores valem (atual - K). funciona com NEGATIVOS (two pointers não)
    vector<int> w = {1, 2, 3, -3, 3};
    ll K = 3, ans = 0, pref = 0;
    map<ll, ll> freq;
    freq[0] = 1;                         // prefixo vazio (essencial!)
    for(int x : w){
        pref += x;
        ans += freq[pref - K];           // freq[] cria chave 0; pode usar find
        freq[pref]++;
    }
    //O(N log N) com map, O(N) com unordered_map
    //versão xor: troque + por ^ e (pref - K) por (pref ^ K)

    //-----existe algum subarray com soma K? (só sim/não)-----
    //mesma ideia, mas sem contar: basta um set com os prefixos já vistos
    //soma[l..r] = psum[r+1] - psum[l] == K  ->  psum[l] == psum[r+1] - K
    //se (psum[r+1] - K) já apareceu antes, existe algum l que fecha a soma
    auto existeSubarrayK = [&](const vector<ll> &ps, ll k) -> bool {
        int tam = ps.size() - 1;         // ps tem N+1 posições
        set<ll> vistos = {0};            // psum[0] = 0 (prefixo vazio)
        for(int rr = 0; rr < tam; rr++){
            ll target = ps[rr + 1] - k;
            if(vistos.count(target)) return true;   // CHECA antes de inserir
            vistos.insert(ps[rr + 1]);
        }
        return false;
    };
    bool achou = existeSubarrayK(psum, 18);   // v tem [5,7,2,4] = 18 -> true
    //O(N log N) com set, O(N) médio com unordered_set
    //ORDEM importa: checar ANTES de inserir ps[r+1]. se inserisse antes,
    //com K = 0 o prefixo acharia ele mesmo e daria true sempre
    //(checando antes, só enxerga prefixos com l <= r -> subarray não vazio)
    //funciona com negativos. se todos os elementos forem >= 0 também dá
    //com two pointers em O(N) e sem memória extra

    //-----achar QUAL é o subarray (devolver l e r)-----
    //troca o set por map: prefixo -> índice onde apareceu
    //(se o prefixo se repete, tanto faz qual índice guardar para achar UM)
    auto achaSubarrayK = [&](const vector<ll> &ps, ll k) -> pair<int,int> {
        int tam = ps.size() - 1;
        map<ll,int> onde;
        onde[0] = 0;                     // psum[0] está no índice 0
        for(int rr = 0; rr < tam; rr++){
            auto it = onde.find(ps[rr + 1] - k);
            if(it != onde.end()) return {it->second, rr};   // intervalo [l, r]
            onde[ps[rr + 1]] = rr + 1;
        }
        return {-1, -1};                 // não existe
    };
    pair<int,int> lr = achaSubarrayK(psum, 18);   // soma[l..r] = 18
    //o l devolvido é o índice no psum, que é o início do subarray em v

    //-----subarrays com soma divisível por M-----
    //soma[l..r] % M == 0  <->  P[l] % M == P[r+1] % M
    int M = 5;
    vector<ll> cm(M, 0);
    cm[0] = 1;
    ll pr = 0, pares = 0;
    for(int x : w){
        pr += x;
        int md = ((pr % M) + M) % M;     // mod positivo (pr pode ser negativo)
        pares += cm[md];
        cm[md]++;
    }
    //ideia: dois prefixos com mesmo resto -> o intervalo entre eles é múltiplo

    //-----maior soma de subarray (Kadane via prefix)-----
    //soma[l..r] = P[r+1] - P[l]. para cada r, queremos o MENOR P[l], l <= r
    ll melhor = LLONG_MIN, menorP = 0;   // menorP começa em P[0] = 0
    for(int i = 0; i < N; i++){
        melhor = max(melhor, psum[i + 1] - menorP);
        menorP = min(menorP, psum[i + 1]);
    }
    //mesmo raciocínio: maior lucro de compra/venda, etc.

    //-----balanço +1/-1 (0 e 1 em mesma quantidade)-----
    //troque 0 por -1: subarray com quantidades iguais <-> soma 0
    //<-> dois prefixos iguais. guarda a PRIMEIRA posição de cada prefixo
    vector<int> bin = {0, 1, 1, 0, 1, 0, 0};
    map<int,int> primeira;
    primeira[0] = -1;                    // prefixo antes do índice 0
    int bal = 0, maior_len = 0;
    for(int i = 0; i < (int)bin.size(); i++){
        bal += bin[i] ? 1 : -1;
        if(primeira.count(bal)) maior_len = max(maior_len, i - primeira[bal]);
        else primeira[bal] = i;
    }
    //mesma ideia: parênteses balanceados, +1 para '(' e -1 para ')'

    //-----prefix max / min / gcd (NÃO respondem intervalo)-----
    vector<int> pmax(N);
    pmax[0] = v[0];
    for(int i = 1; i < N; i++) pmax[i] = max(pmax[i - 1], v[i]);
    //pmax[i] = maior entre v[0..i]. só serve para PREFIXOS, não [l, r]
    //(não dá pra "tirar" o max). para intervalos: sparse table O(1) após
    //O(N log N), ou segment tree O(log N). gcd idem.
    //truque: prefix + suffix juntos dão "tudo menos o elemento i":
    //  gcd sem o elemento i = gcd(pref[i-1], suf[i+1])

    //-----prefix de produto (módulo primo)-----
    //produto[l..r] = pp[r+1] * inverso(pp[l])  (inverso modular, mod primo)
    //quebra se algum elemento for 0 (mod p) -> tratar zeros à parte

    //-----soma de intervalo em vetor ordenado + busca binária-----
    //somar todos os elementos <= x: idx = upper_bound(...) - begin; psum[idx]

    //-----dicas gerais-----
    //1) sempre ll no psum
    //2) psum com N+1 e psum[0]=0 evita if(l == 0)
    //3) o -K, o mod ou o xor aparecem como "procurar prefixo anterior"
    //4) tem atualização no vetor? BIT / segment tree
    //5) quando o problema pede "quantos subarrays" ou "maior subarray com
    //   propriedade", pense: a propriedade vira uma relação entre DOIS prefixos

    cout << soma << " " << soma1 << " " << xr << " " << qa << " "
         << qtd_pares << " " << somaRet << " " << ans << " " << pares << " "
         << melhor << " " << maior_len << " " << media << " "
         << achou << " " << lr.first << " " << lr.second << "\n";
    return 0;
}
