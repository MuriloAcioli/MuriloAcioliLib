/*
    CADERNO DE MARATONA - STL + AD HOC (C++17)
    Referencia rapida. Compila com: g++ -std=c++17 caderno_maratona.cpp

    INDICE
    [ PARTE 1 - STL ]
      1  I/O e formatacao
      2  Tipos, limites e overflow
      3  pair e tuple
      4  vector
      5  string
      6  array
      7  stack
      8  queue
      9  deque
      10 priority_queue
      11 set / multiset
      12 map / multimap
      13 unordered_set / unordered_map (+ hash anti-TLE)
      14 bitset
      15 <algorithm> e <numeric>
      16 Manipulacao de bits
      17 Lambdas e comparadores custom
    [ PARTE 2 - AD HOC ]
      A1 Simulacao
      A2 Grid (4/8 direcoes)
      A3 Data e hora
      A4 Strings (palindromo, anagrama, cifra, RLE)
      A5 Conversao de base
      A6 Digitos e numeros
      A7 Exponenciacao rapida
      A8 Padroes uteis (prefix sum, dois ponteiros, compressao)
    [ DICAS / ARMADILHAS ]
*/

#include<bits/stdc++.h>
using namespace std;


/* ==================== PARTE 1 - STL ==================== */

/* ===== 1. I/O E FORMATACAO ===== */
void ex_io(){
    int n;
    cin >> n;                                   // leitura basica

    int x;
    while(cin >> x){ /* processa ate o fim do arquivo (EOF) */ }

    int t; cin >> t;
    while(t--){ /* T casos de teste */ }

    cin.ignore();                               // descarta o '\n' que sobrou do >>
    string linha;
    getline(cin, linha);                        // le a linha inteira (com espacos)

    stringstream ss(linha);                     // quebrar linha em tokens
    int y;
    while(ss >> y){ /* cada numero da linha */ }

    stringstream ss2(linha);                    // quebrar por delimitador
    string tok;
    while(getline(ss2, tok, ',')){ /* cada campo separado por virgula */ }

    double d = 3.14159;
    cout << fixed << setprecision(2) << d << "\n";      // 3.14
    cout << setw(5) << setfill('0') << 42 << "\n";      // 00042
    cout << '\n';                               // use '\n', nao endl (endl da flush = lento)
}


/* ===== 2. TIPOS, LIMITES E OVERFLOW ===== */
void ex_tipos(){
    int a;                    // ~ +-2.1e9   (32 bits)
    long long b;              // ~ +-9.2e18  (64 bits) -> use ao multiplicar
    unsigned long long c;     // ~ 1.8e19
    // __int128 big;          // ~ +-1.7e38  (nao imprime direto)

    cout << INT_MAX << "\n";      // 2147483647
    cout << LLONG_MAX << "\n";    // 9223372036854775807
    const int INF = 1e9;          // "infinito" seguro p/ somar sem estourar int
    const long long LINF = 1e18;  // idem p/ long long

    double x = 0.1, y = 0.1;
    if(fabs(x - y) < 1e-9){ /* iguais - nunca use == com double */ }
}


/* ===== 3. pair E tuple ===== */
void ex_pair(){
    pair<int,string> p = {1, "abc"};
    p = make_pair(2, "xyz");
    cout << p.first << " " << p.second << "\n";
    auto [num, txt] = p;                        // structured binding (C++17)

    vector<pair<int,int>> v = {{3,1},{1,2},{1,1}};
    sort(v.begin(), v.end());                   // compara por first, depois second

    tuple<int,int,string> t = {1, 2, "k"};
    int primeiro = get<0>(t);
    get<2>(t) = "novo";
    int aa, bb; string cc;
    tie(aa, bb, cc) = t;                        // desempacota; use ignore p/ descartar campo
}


/* ===== 4. vector ===== */
void ex_vector(){
    vector<int> v;                              // vazio
    vector<int> a(5);                           // 5 zeros
    vector<int> b(5, 7);                        // 5 setes
    vector<int> c = {1, 2, 3};

    v.push_back(9);                             // insere no fim - O(1) amortizado
    v.emplace_back(10);                         // idem, constroi no lugar
    v.pop_back();                               // remove do fim - O(1)
    int primeiro = v.front();
    int ultimo = v.back();
    int tam = v.size();
    bool vazio = v.empty();
    v.clear();

    c[0] = 5;                                   // acesso sem checagem
    c.at(1) = 6;                                // lanca excecao se fora do limite

    for(int val : c){ /* leitura */ }
    for(int& val : c){ val *= 2; }              // por referencia p/ modificar
    for(int i = 0; i < (int)c.size(); i++){ /* c[i] */ }

    c.insert(c.begin() + 1, 99);                // inserir no meio - O(n)
    c.erase(c.begin() + 1);                     // apagar no meio - O(n)
    c.erase(c.begin(), c.begin() + 2);          // apaga intervalo

    c.resize(10);                               // muda tamanho
    c.assign(4, 0);                             // vira {0,0,0,0}

    sort(c.begin(), c.end());
    reverse(c.begin(), c.end());

    int n = 3, m = 4;                           // matriz n x m com 0
    vector<vector<int>> mat(n, vector<int>(m, 0));
    mat[1][2] = 5;

    vector<vector<vector<int>>> g(2, vector<vector<int>>(2, vector<int>(2, 0)));
}


/* ===== 5. string ===== */
void ex_string(){
    string s = "banana";
    int n = s.size();
    char c = s[0];                              // 'b'
    s += "!";                                   // concatena
    s.push_back('?');
    string sub = s.substr(1, 3);                // 3 chars a partir do indice 1 -> "ana"
    string ate_fim = s.substr(2);              // do indice 2 ate o fim

    size_t pos = s.find("nan");                 // indice, ou string::npos se nao achar
    if(pos != string::npos){ /* achou */ }
    size_t r = s.rfind("a");                    // ultima ocorrencia

    s.insert(2, "XY");                          // insere "XY" antes do indice 2
    s.replace(1, 3, "OO");                      // troca 3 chars a partir do idx 1 por "OO"
    s.erase(2, 3);                              // apaga 3 chars a partir do indice 2 - O(n)
    s.erase(s.begin() + 1);                     // apaga UM char pelo iterador
    s.erase(s.begin(), s.begin() + 2);          // apaga intervalo [inicio, fim)
    s.pop_back();                               // remove o ultimo char
    s.erase(remove(s.begin(), s.end(), 'a'), s.end());   // apaga TODAS as 'a' (C++20: erase(s,'a'))
    s.clear();                                  // apaga tudo

    int xi = stoi("42");
    long long xll = stoll("10000000000");
    double xd = stod("3.14");
    int bin = stoi("1010", nullptr, 2);         // interpreta em base 2 -> 10
    string t = to_string(255);

    int dig = '7' - '0';                        // 7
    char ch = 'a' + 3;                          // 'd'
    if(isdigit(c)){} if(isalpha(c)){}
    char up = toupper('a');                     // 'A'
    char lo = tolower('B');                     // 'b'

    transform(s.begin(), s.end(), s.begin(), ::toupper);   // maiuscula toda

    reverse(s.begin(), s.end());
    sort(s.begin(), s.end());                   // ordena caracteres
}


/* ===== 6. array (tamanho fixo em tempo de compilacao) ===== */
void ex_array(){
    array<int, 4> a = {1, 2, 3, 4};
    a[0] = 9;
    int n = a.size();
    sort(a.begin(), a.end());
    // util quando o tamanho e fixo e conhecido (ex.: coordenadas, direcoes)
}


/* ===== 7. stack (LIFO) ===== */
void ex_stack(){
    stack<int> st;
    st.push(1);
    st.push(2);
    int topo = st.top();                        // 2 - O(1)
    st.pop();                                   // remove o topo (NAO retorna valor)
    bool vazio = st.empty();
    int tam = st.size();
}


/* ===== 8. queue (FIFO) ===== */
void ex_queue(){
    queue<int> q;
    q.push(1);
    q.push(2);
    int frente = q.front();                     // 1
    int tras = q.back();                        // 2
    q.pop();                                    // remove da frente
    bool vazio = q.empty();
    int tam = q.size();
}


/* ===== 9. deque (fila dupla) ===== */
void ex_deque(){
    deque<int> dq;
    dq.push_back(1);
    dq.push_front(2);                           // {2, 1}
    dq.pop_back();
    dq.pop_front();
    dq.push_back(5); dq.push_back(6);
    int x = dq[0];                              // acesso aleatorio como vector
    int f = dq.front(), b = dq.back();
}


/* ===== 10. priority_queue (heap) ===== */
void ex_pq(){
    priority_queue<int> maxheap;                // maior no topo (padrao)
    maxheap.push(3); maxheap.push(1); maxheap.push(5);
    int maior = maxheap.top();                  // 5 - O(1)
    maxheap.pop();                              // remove o topo - O(log n)

    priority_queue<int, vector<int>, greater<int>> minheap;   // menor no topo
    minheap.push(3); minheap.push(1);
    int menor = minheap.top();                  // 1

    // min-heap de pair (ordena por first): classico p/ Dijkstra {dist, no}
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({10, 2});
    pq.push({5, 1});                            // topo = {5, 1}

    auto cmp = [](const pair<int,int>& a, const pair<int,int>& b){
        return a.second > b.second;             // menor .second no topo
    };
    priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> pq2(cmp);
    pq2.push({1, 9}); pq2.push({2, 3});
}


/* ===== 11. set / multiset (ordenado, balanceado) ===== */
void ex_set(){
    set<int> s;                                 // sem repetidos, ordenado
    s.insert(3); s.insert(1); s.insert(3);      // {1, 3}
    bool tem = s.count(3);                       // 0 ou 1 - O(log n)
    auto it = s.find(3);                        // iterador, ou s.end()
    s.erase(3);                                 // apaga o valor

    s.insert(10); s.insert(20); s.insert(30);
    if(!s.empty()){
        int menor = *s.begin();
        int maior = *s.rbegin();
    }

    // busca por posicao: USE os metodos do set, NAO std::lower_bound!
    auto lb = s.lower_bound(20);                // 1o >= 20 -> 20  - O(log n)
    auto ub = s.upper_bound(20);                // 1o >  20 -> 30
    // std::lower_bound(s.begin(),...) seria O(n): iterador nao e random-access

    for(int x : s){ /* percorre em ordem crescente */ }

    multiset<int> ms;                           // permite repetidos
    ms.insert(5); ms.insert(5); ms.insert(5);
    ms.erase(5);                                // CUIDADO: apaga TODAS as ocorrencias
    ms.insert(5); ms.insert(5);
    ms.erase(ms.find(5));                       // apaga so UMA ocorrencia
    int qtd = ms.count(5);

    set<int, greater<int>> sd;                  // comparador custom (decrescente)
    sd.insert(1); sd.insert(3);                 // itera 3, 1
}


/* ===== 12. map / multimap (chave->valor, ordenado por chave) ===== */
void ex_map(){
    map<string,int> mp;
    mp["a"] = 1;                                // insere/atualiza - O(log n)
    mp["b"]++;                                  // se nao existe, cria com 0 e incrementa
    int v = mp["a"];

    // CUIDADO: mp["x"] CRIA a chave "x" com 0 se nao existir.
    // Para so consultar sem criar, use count/find:
    if(mp.count("a")){ /* existe */ }
    auto it = mp.find("a");
    if(it != mp.end()){ int val = it->second; }

    mp.erase("a");
    int tam = mp.size();

    for(auto& [chave, valor] : mp){ /* ordenado por chave */ }
    for(auto it2 = mp.begin(); it2 != mp.end(); ++it2){
        // it2->first, it2->second
    }
    // mp.at("z"); -> lanca excecao se a chave nao existe (e nao cria)

    map<int,int> m2;
    m2[10] = 1; m2[20] = 2; m2[30] = 3;
    auto lb = m2.lower_bound(20);               // aponta p/ chave 20

    multimap<int,int> mm;                       // chaves repetidas (sem [])
    mm.insert({1, 100});
    mm.insert({1, 200});
    auto range = mm.equal_range(1);             // [first, second) com todas as chaves 1
}


/* ===== 13. unordered_set / unordered_map (hash, O(1) medio) ===== */

// hash custom p/ evitar TLE em testes anti-hash (Codeforces etc.)
struct chash {
    static uint64_t splitmix64(uint64_t x){
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED =
            chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED);
    }
};

void ex_unordered(){
    unordered_set<int> us;                      // NAO e ordenado
    us.insert(5);
    bool tem = us.count(5);
    us.erase(5);

    unordered_map<int,int> um;
    um[3] = 9;
    um[3]++;

    unordered_map<long long, int, chash> seguro;    // versao anti-hash
    seguro.reserve(1 << 20);                    // reserve p/ evitar rehash
    seguro[123456789LL] = 1;
}


/* ===== 14. bitset (tamanho fixo, super rapido) ===== */
void ex_bitset(){
    bitset<32> b(13);                           // a partir dos bits de um inteiro
    bitset<8> c("10101100");                    // de string (indice 0 = bit mais a direita)

    b.set(0);                                   // liga bit 0
    b.reset(1);                                 // desliga bit 1
    b.flip(2);                                  // inverte bit 2
    bool bit = b.test(3);                       // ou b[3]
    int qtd = b.count();                        // numero de bits ligados (popcount)
    bool algum = b.any();
    bool nenhum = b.none();
    bool todos = b.all();

    bitset<8> d = c & bitset<8>("11110000");    // operacoes bit a bit (mesmo tamanho)
    bitset<8> e = c | c;
    bitset<8> f = c << 2;

    unsigned long val = b.to_ulong();
    string str = c.to_string();
    // uso classico: crivo, DP de subconjuntos, acelerar O(n^2 / 64)
}


/* ===== 15. <algorithm> E <numeric> ===== */
void ex_algo(){
    vector<int> v = {4, 2, 5, 1, 3};

    sort(v.begin(), v.end());                         // crescente - O(n log n)
    sort(v.begin(), v.end(), greater<int>());         // decrescente
    sort(v.begin(), v.end(), [](int a, int b){        // custom
        return a > b;
    });
    stable_sort(v.begin(), v.end());                  // mantem ordem relativa

    bool existe = binary_search(v.begin(), v.end(), 3);   // vetor DEVE estar ordenado
    auto lb = lower_bound(v.begin(), v.end(), 3);     // 1o >= 3
    auto ub = upper_bound(v.begin(), v.end(), 3);     // 1o >  3
    int idx = lb - v.begin();                         // indice do resultado
    int qtd3 = ub - lb;                               // quantos elementos == 3

    int mn = *min_element(v.begin(), v.end());
    int mx = *max_element(v.begin(), v.end());
    auto mm = minmax_element(v.begin(), v.end());     // {min_it, max_it}
    int menor = min(3, 5), maior = max(3, 5);
    int m3 = max({1, 9, 4});                          // de uma lista

    long long soma = accumulate(v.begin(), v.end(), 0LL);    // 0LL evita overflow!
    long long prod = accumulate(v.begin(), v.end(), 1LL, multiplies<long long>());

    vector<int> pre(v.size());
    partial_sum(v.begin(), v.end(), pre.begin());     // somas prefixas

    vector<int> ids(5);
    iota(ids.begin(), ids.end(), 0);                  // 0,1,2,3,4

    int c3 = count(v.begin(), v.end(), 3);
    int cp = count_if(v.begin(), v.end(), [](int x){ return x % 2 == 0; });
    auto itf = find(v.begin(), v.end(), 5);
    bool todos = all_of(v.begin(), v.end(), [](int x){ return x > 0; });
    bool algum = any_of(v.begin(), v.end(), [](int x){ return x > 4; });

    sort(v.begin(), v.end());                         // remover duplicatas:
    v.erase(unique(v.begin(), v.end()), v.end());     // ordene antes p/ tirar todas

    vector<int> p = {1, 2, 3};                        // permutacoes (vetor ORDENADO)
    do {
        // usa a permutacao p
    } while(next_permutation(p.begin(), p.end()));    // O(n) por chamada

    reverse(v.begin(), v.end());
    rotate(v.begin(), v.begin() + 2, v.end());        // rotaciona a esquerda
    fill(v.begin(), v.end(), 0);
    nth_element(v.begin(), v.begin() + 2, v.end());   // poe o k-esimo no lugar - O(n) medio

    int g = gcd(12, 18);                              // 6  (C++17, <numeric>)
    int l = lcm(4, 6);                                // 12
    int g2 = __gcd(12, 18);                           // versao GCC classica
    int cl = clamp(15, 0, 10);                        // 10 (limita ao intervalo)
}


/* ===== 16. MANIPULACAO DE BITS ===== */
void ex_bits(){
    int x = 22;                                 // 10110

    bool bi = (x >> 2) & 1;                     // valor do bit 2
    x |= (1 << 3);                              // liga bit 3
    x &= ~(1 << 1);                             // desliga bit 1
    x ^= (1 << 0);                              // inverte bit 0
    // para long long use 1LL << i

    int bits = __builtin_popcount(x);           // qts bits ligados (int)
    int bitsll = __builtin_popcountll(1LL << 40);   // versao long long
    int zeros_esq = __builtin_clz(x);           // zeros a esquerda (INDEFINIDO p/ x=0)
    int zeros_dir = __builtin_ctz(x);           // zeros a direita  (INDEFINIDO p/ x=0)
    int par = __builtin_parity(x);              // paridade da qtd de bits
    int hb = __lg(x);                           // floor(log2(x)) = posicao do bit alto

    int menor_bit = x & (-x);                   // isola o bit ligado mais baixo
    x &= (x - 1);                               // remove o bit ligado mais baixo
    bool pot2 = x && !(x & (x - 1));            // x e potencia de 2?

    int mask = 13;                              // iterar TODOS os subconjuntos de mask
    for(int sub = mask; sub > 0; sub = (sub - 1) & mask){
        // sub percorre os subconjuntos nao-vazios de mask - O(3^n) no total
    }

    int m = 22;                                 // iterar sobre os bits ligados
    while(m){
        int b = m & (-m);                       // bit mais baixo
        int pos = __builtin_ctz(m);             // posicao dele
        m -= b;
    }
}


/* ===== 17. LAMBDAS E COMPARADORES CUSTOM ===== */
void ex_lambda(){
    // sintaxe: [captura](parametros) -> retorno { corpo }
    auto soma = [](int a, int b){ return a + b; };
    int r = soma(2, 3);

    int fator = 10;
    auto mult = [fator](int x){ return x * fator; };    // captura por valor
    auto inc  = [&fator](){ fator++; };                 // captura por referencia
    auto tudo = [&](int x){ return x + fator; };        // captura tudo por ref

    vector<pair<int,int>> v = {{1,5},{2,3},{3,9}};
    sort(v.begin(), v.end(), [](const pair<int,int>& a, const pair<int,int>& b){
        return a.second < b.second;                     // ordena por .second
    });

    // lambda recursiva (C++14+): passe a si mesma como primeiro argumento
    auto fib = [&](auto&& self, int n) -> long long {
        if(n <= 1){ return n; }
        return self(self, n - 1) + self(self, n - 2);
    };
    long long f10 = fib(fib, 10);

    // alternativa com std::function (um pouco mais lenta, mas se auto-referencia direto)
    function<int(int)> fat = [&](int n){
        return n <= 1 ? 1 : n * fat(n - 1);
    };
    int f5 = fat(5);
}


/* ==================== PARTE 2 - AD HOC ==================== */

/* ===== A1. SIMULACAO ===== */
// Regra: faca EXATAMENTE o que o enunciado descreve, passo a passo.
// Ex.: Josephus - n pessoas em circulo, elimina cada k-esima.
int josephus(int n, int k){
    queue<int> q;
    for(int i = 1; i <= n; i++){ q.push(i); }
    while((int)q.size() > 1){
        for(int i = 0; i < k - 1; i++){
            q.push(q.front());
            q.pop();
        }
        q.pop();                                // elimina o k-esimo
    }
    return q.front();
}


/* ===== A2. GRID (movimento em 4 / 8 direcoes) ===== */
int dx4[] = {1, -1, 0, 0};
int dy4[] = {0, 0, 1, -1};
int dx8[] = {1, -1, 0, 0, 1, 1, -1, -1};
int dy8[] = {0, 0, 1, -1, 1, -1, 1, -1};

void ex_grid(){
    int n = 5, m = 5;
    vector<vector<int>> g(n, vector<int>(m, 0));

    auto dentro = [&](int r, int c){
        return r >= 0 && r < n && c >= 0 && c < m;
    };

    int r = 2, c = 2;
    for(int d = 0; d < 4; d++){
        int nr = r + dx4[d], nc = c + dy4[d];
        if(dentro(nr, nc)){ /* vizinho valido */ }
    }
    // flood fill / BFS / DFS em grade usam exatamente esse padrao de vizinhos
}


/* ===== A3. DATA E HORA ===== */
bool bissexto(int y){
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int dias_no_mes(int m, int y){
    int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if(m == 2 && bissexto(y)){ return 29; }
    return dias[m - 1];
}

// dia da semana (Zeller): 0=sabado, 1=domingo, 2=segunda, ..., 6=sexta
int dia_semana(int d, int m, int y){
    if(m < 3){ m += 12; y -= 1; }
    int k = y % 100, j = y / 100;
    return (d + 13 * (m + 1) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;
}

void ex_data(){
    int total_seg = 3725;                       // normalize sempre com / e %
    int h = total_seg / 3600;
    int mi = (total_seg % 3600) / 60;
    int se = total_seg % 60;                    // 01:02:05

    int diff = ((10 - 22) % 24 + 24) % 24;      // diferenca circular tratando negativo
}


/* ===== A4. STRINGS (padroes ad hoc) ===== */
bool palindromo(const string& s){
    int i = 0, j = (int)s.size() - 1;
    while(i < j){
        if(s[i] != s[j]){ return false; }
        i++; j--;
    }
    return true;
}

bool anagrama(string a, string b){
    if(a.size() != b.size()){ return false; }
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    return a == b;
}

// cifra de Cesar / ROT-k (so letras minusculas)
string cesar(string s, int k){
    for(char& c : s){
        if(c >= 'a' && c <= 'z'){
            c = 'a' + (c - 'a' + k % 26 + 26) % 26;
        }
    }
    return s;
}

// run-length encoding: "aaabb" -> "a3b2"
string rle(const string& s){
    string res;
    for(int i = 0; i < (int)s.size(); ){
        int j = i;
        while(j < (int)s.size() && s[j] == s[i]){ j++; }
        res += s[i] + to_string(j - i);
        i = j;
    }
    return res;
}

void ex_string_adhoc(){
    string s = "banana";                        // frequencia de caracteres (minusculas)
    int freq[26] = {0};
    for(char c : s){ freq[c - 'a']++; }
}


/* ===== A5. CONVERSAO DE BASE ===== */
// decimal -> base b (2..36), como string
string para_base(long long n, int b){
    if(n == 0){ return "0"; }
    bool neg = n < 0; n = llabs(n);
    string s;
    while(n > 0){
        int d = n % b;
        s += (d < 10 ? char('0' + d) : char('A' + d - 10));
        n /= b;
    }
    if(neg){ s += '-'; }
    reverse(s.begin(), s.end());
    return s;
}

// base b -> decimal
long long de_base(const string& s, int b){
    long long n = 0;
    for(char c : s){
        int d;
        if(c >= '0' && c <= '9'){ d = c - '0'; }
        else { d = toupper(c) - 'A' + 10; }
        n = n * b + d;
    }
    return n;
}


/* ===== A6. DIGITOS E NUMEROS ===== */
int soma_digitos(long long n){
    int s = 0; n = llabs(n);
    while(n > 0){ s += n % 10; n /= 10; }
    return s;
}

int qtd_digitos(long long n){
    if(n == 0){ return 1; }
    int c = 0; n = llabs(n);
    while(n > 0){ c++; n /= 10; }
    return c;
}

long long inverte_num(long long n){
    long long r = 0;
    while(n > 0){ r = r * 10 + n % 10; n /= 10; }
    return r;
}

bool primo(long long n){
    if(n < 2){ return false; }
    for(long long i = 2; i * i <= n; i++){
        if(n % i == 0){ return false; }
    }
    return true;
}


/* ===== A7. EXPONENCIACAO RAPIDA ===== */
long long pot(long long b, long long e){                    // b^e
    long long r = 1;
    while(e > 0){
        if(e & 1){ r *= b; }
        b *= b;
        e >>= 1;
    }
    return r;
}

long long pot_mod(long long b, long long e, long long mod){ // b^e % mod
    long long r = 1; b %= mod;
    while(e > 0){
        if(e & 1){ r = r * b % mod; }
        b = b * b % mod;
        e >>= 1;
    }
    return r;
}


/* ===== A8. PADROES UTEIS ===== */
void ex_padroes(){
    vector<int> v = {2, 1, 4, 3, 5};
    int n = v.size();

    // --- soma de prefixo (consulta soma de intervalo em O(1)) ---
    vector<long long> pre(n + 1, 0);
    for(int i = 0; i < n; i++){ pre[i + 1] = pre[i] + v[i]; }
    int l = 1, r = 3;
    long long soma = pre[r + 1] - pre[l];       // soma de [l, r] inclusivo, 0-indexed

    // --- soma de prefixo 2D ---
    int lin = 3, col = 3;
    vector<vector<long long>> a(lin, vector<long long>(col, 1));
    vector<vector<long long>> p(lin + 1, vector<long long>(col + 1, 0));
    for(int i = 0; i < lin; i++){
        for(int j = 0; j < col; j++){
            p[i+1][j+1] = a[i][j] + p[i][j+1] + p[i+1][j] - p[i][j];
        }
    }
    int r1 = 0, c1 = 0, r2 = 1, c2 = 1;         // soma do retangulo (r1,c1)..(r2,c2)
    long long ret = p[r2+1][c2+1] - p[r1][c2+1] - p[r2+1][c1] + p[r1][c1];

    // --- dois ponteiros: menor subarray com soma >= S (valores positivos) ---
    long long S = 6, cur = 0;
    int best = INT_MAX, li = 0;
    for(int ri = 0; ri < n; ri++){
        cur += v[ri];
        while(cur >= S){
            best = min(best, ri - li + 1);
            cur -= v[li++];
        }
    }

    // --- compressao de coordenadas ---
    vector<int> vals = v;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int x = 4;
    int idx = lower_bound(vals.begin(), vals.end(), x) - vals.begin();

    // --- contagem por frequencia (quando os valores sao pequenos) ---
    int cnt[100] = {0};
    for(int y : v){ cnt[y]++; }
}


/* ==================== DICAS / ARMADILHAS ====================
   - Overflow: int estoura em ~2.1e9. Ao multiplicar, use long long
     (ex.: (long long)a * b). Somar N vezes tambem estoura.
   - Zere arrays/estruturas GLOBAIS entre casos de teste.
   - Ponto flutuante: nunca compare com ==; use fabs(a - b) < 1e-9.
   - Use '\n' em vez de endl (endl faz flush e deixa lento em loops grandes).
   - printf de long long: use %lld (scanf idem).
   - getline apos cin >> : chame cin.ignore() antes p/ descartar o '\n' pendente.
   - map["x"] CRIA a chave se nao existir. Consulte com .count() / .find().
   - multiset.erase(v) apaga TODAS; use erase(find(v)) p/ apagar so uma.
   - Em set/map use os metodos lower_bound/upper_bound (O(log n)),
     nunca std::lower_bound (O(n) pois o iterador nao e random-access).
   - unordered_map pode dar TLE em teste anti-hash -> use o chash acima.
   - __builtin_clz / __builtin_ctz sao INDEFINIDOS para 0. Trate o 0 antes.
   - Divisao inteira trunca em direcao ao zero: -7 / 2 == -3 (nao -4).
   - Modulo sempre positivo: ((a % m) + m) % m.
   - INF: some com folga. Use 1e9 (int) ou 1e18 (ll) e evite INF + INF.
============================================================ */


int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    return 0;
}
