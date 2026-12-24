#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== FUNÇÕES DA <algorithm> / <numeric> =====================
// quase todas recebem um intervalo [begin, end)  (end é EXCLUSIVO)

//comparador para sort (definir antes do main)
bool compara(int x, int y){
    //se estiver na ordem certa, return true
    //caso contrário, return false
    // nao colocar >= !!!
    return x > y;       // exemplo: decrescente
}

int main(){
    vector<int> vec = {5, 2, 8, 2, 9, 1, 5, 5};
    int x = 5;

    //-----sort-----  O(N log N)
    sort(vec.begin(), vec.end());                 // crescente
    sort(vec.rbegin(), vec.rend());               // decrescente (iteradores reversos)
    sort(vec.begin(), vec.end(), greater<int>()); // decrescente (outra forma)
    sort(vec.begin(), vec.end(), compara);        // com função própria
    sort(vec.begin(), vec.begin() + 3);           // ordena só os 3 primeiros
    // o comparador precisa ser "estrito" (< e nunca <=), senão pode dar RE

    //agora usando um vetor de pares
    vector<pair<int,int> > v2 = {{2,1},{1,5},{2,0}};
    //ordenar somente o primeiro elemento do par
    auto f = [](auto &a, auto &b){
        return a.first < b.first;
    };
    stable_sort(v2.begin(), v2.end(), f);   // stable mantém a ordem relativa dos iguais
    // sort normal NÃO garante estabilidade

    //-----erase-----
    sort(vec.begin(), vec.end());
    vec.erase(vec.begin() + 2);                   // remove índice 2     O(N)
    vec.erase(vec.begin() + 1, vec.begin() + 4);  // remove índices 1 a 3  O(N)
    //complexidade: O(N) para containers de acesso contínuo (vector)
    //O(log N) para containers de acesso ordenado (set)

    //remover por valor (erase-remove)
    vec = {5, 2, 8, 2, 9, 1, 5, 5};
    vec.erase(remove(vec.begin(), vec.end(), 5), vec.end());   // tira todos os 5
    //remover por condição
    vec.erase(remove_if(vec.begin(), vec.end(), [](int a){ return a % 2 == 0; }), vec.end());
    // C++20: erase(vec, 5) e erase_if(vec, pred)

    //-----unique-----
    //remove elementos duplicados consecutivos
    //ex: v = {1,1,1,2,2,3,3,3} -> v = {1,2,3}
    vec = {3, 1, 3, 2, 1, 2};
    //primeiro ordenar para agrupar os duplicados
    sort(vec.begin(), vec.end());
    //se não usar erase, os elementos duplicados só vão pro final
    //aplicar erase-unique
    vec.erase(unique(vec.begin(), vec.end()), vec.end());   // {1,2,3}
    //complexidade O(N)
    // isso é a "compressão de coordenadas" (junto com lower_bound)


    // Calcula (base^exp) % mod em tempo O(log exp)
    long long power(long long base, long long exp, long long mod) {
        long long res = 1;
        base %= mod; // Garante que a base inicial e menor que o mod
    
        while (exp > 0) {
            if (exp % 2 == 1) {
                res = (res * base) % mod;
            }
            base = (base * base) % mod;
            exp /= 2;
        }
        return res;
    }

    
    //----binary search-----  (vetor precisa estar ORDENADO)
    vec = {1, 2, 2, 2, 5, 8};
    //ver se o elemento x está
    bool existe = binary_search(vec.begin(), vec.end(), x);

    //pegar o índice da primeira ocorrencia
    //ou primeiro elemento maior ou igual
    auto it_lower = lower_bound(vec.begin(), vec.end(), 2);
    int index = it_lower - vec.begin();           // 1

    //pegar o índice do primeiro elemento após o último x
    //(primeiro elemento estritamente maior)
    auto it_upper = upper_bound(vec.begin(), vec.end(), 2);

    //ver a quantidade de ocorrência
    int count_x = it_upper - it_lower;            // 3
    // se it == vec.end(), nenhum elemento satisfaz (não dereferenciar!)
    // quantidade de elementos < x:   lower_bound(x) - begin
    // quantidade de elementos <= x:  upper_bound(x) - begin
    // com comparador/ordem decrescente: lower_bound(b, e, x, greater<int>())
    //complexidade O(log N)

    //-----accumulate-----
    //somar elementos numa faixa
    ll soma = accumulate(vec.begin(), vec.end(), 0LL);
    //0LL pra evitar overflow (o tipo do 3º argumento define o tipo da soma)
    // multiplicar: accumulate(b, e, 1LL, multiplies<ll>())
    //complexidade O(N)

    //-----reverse-----
    //inverter a ordem dos elementos
    reverse(vec.begin(), vec.end());
    //complexidade O(N)
    // (reverse recebe só 2 argumentos)

    //char pra letra e vice e versa
    //a = 1, b = 2....

        // Ex: 1 -> 'a', 2 -> 'b'
    char numeroParaLetra(int n) {
        return 'a' + (n - 1);
    }


    // Ex: 'a' -> 1, 'b' -> 2
    int letraParaNumero(char c) {
        return (c - 'a') + 1;
    }
    

    //-----min e max-----
    int mn = *min_element(vec.begin(), vec.end());
    int mx = *max_element(vec.begin(), vec.end());
    // min_element devolve ITERADOR, por isso o *
    int idx_mx = max_element(vec.begin(), vec.end()) - vec.begin(); // índice do máximo
    // vetor vazio -> iterador = end() -> não dereferenciar
    int a = min(3, 5), b = max(3, 5);
    int menor3 = min({1, 2, 3});          // lista de inicialização
    // min(int, long long) NÃO compila (tipos diferentes). use min<ll>(a, b) ou cast
    // minimizar: mn = min(mn, novo);   maximizar: mx = max(mx, novo);

    //-----swap-----
    swap(a, b);

    //-----fill / iota-----
    vector<int> z(5);
    fill(z.begin(), z.end(), -1);         // tudo -1
    iota(z.begin(), z.end(), 0);          // 0,1,2,3,4  (preenche crescente)
    // iota + sort com comparador = "argsort" (ordena índices)
    vector<int> ord(vec.size());
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j){ return vec[i] < vec[j]; });
    // array comum: memset(arr, 0, sizeof arr) funciona só para 0 e -1

    //-----count / find-----
    int qtd = count(vec.begin(), vec.end(), 2);               // quantos 2   O(N)
    int qtd2 = count_if(vec.begin(), vec.end(), [](int a){ return a > 1; });
    auto it = find(vec.begin(), vec.end(), 5);                // O(N)
    if(it != vec.end()) cout << "indice " << it - vec.begin() << "\n";

    //-----all_of / any_of / none_of-----
    bool todos = all_of(vec.begin(), vec.end(), [](int a){ return a > 0; });
    bool algum = any_of(vec.begin(), vec.end(), [](int a){ return a > 7; });

    //-----is_sorted-----
    bool ord_ok = is_sorted(vec.begin(), vec.end());

    //-----soma de prefixos-----
    vector<int> arr = {3, 1, 4, 1, 5};
    vector<ll> pref(arr.size());
    partial_sum(arr.begin(), arr.end(), pref.begin());   // {3,4,8,9,14}
    // soma de [l, r] = pref[r] - (l ? pref[l-1] : 0)
    // adjacent_difference faz o inverso (diferenças)

    //-----next_permutation (todas as permutações)-----
    vector<int> p = {1, 2, 3};     // começar ORDENADO para passar por todas
    do {
        for(int e : p) cout << e << " ";
        cout << "\n";
    } while(next_permutation(p.begin(), p.end()));
    // O(N!) no total. prev_permutation vai pro sentido contrário

    //-----rotate-----
    vector<int> r = {1, 2, 3, 4, 5};
    rotate(r.begin(), r.begin() + 2, r.end());   // {3,4,5,1,2}  (esquerda 2)

    //-----nth_element-----
    // coloca o k-ésimo menor na posição k em O(N) médio (resto sem ordem)
    vector<int> t = {9, 1, 8, 2, 7};
    nth_element(t.begin(), t.begin() + 2, t.end());   // t[2] = 7 (3º menor)

    //-----operações em conjuntos ORDENADOS-----
    vector<int> s1 = {1, 2, 3, 4}, s2 = {3, 4, 5}, res;
    set_intersection(s1.begin(), s1.end(), s2.begin(), s2.end(), back_inserter(res)); // {3,4}
    res.clear();
    set_union(s1.begin(), s1.end(), s2.begin(), s2.end(), back_inserter(res));        // {1..5}
    res.clear();
    set_difference(s1.begin(), s1.end(), s2.begin(), s2.end(), back_inserter(res));   // {1,2}

    //-----matemática-----
    ll g = gcd(12LL, 18LL);               // 6   (C++17, <numeric>)
    ll l = lcm(12LL, 18LL);               // 36
    // __gcd(a, b) é a versão antiga (GCC)
    int cl = clamp(15, 0, 10);            // 10  (limita a [0, 10])  C++17
    // abs(x) para int, llabs/abs para long long, fabs para double

    //-----builtins do GCC (bits)-----
    int bits = __builtin_popcount(13);        // 3   (quantidade de bits 1)
    int bits_ll = __builtin_popcountll(13LL); // versão long long
    int clz = __builtin_clz(8);               // zeros à esquerda (int != 0)
    int ctz = __builtin_ctz(8);               // zeros à direita = 3
    int log2_floor = 31 - __builtin_clz(8);   // floor(log2(8)) = 3
    // x & (x-1) apaga o bit 1 mais baixo; x & -x isola o bit 1 mais baixo
    // 1 << i = 2^i  (use 1LL << i se i >= 31)

    //-----lambda com captura-----
    int limite = 3;
    auto maior_que = [&](int a){ return a > limite; };   // [&] captura por referência
    int c3 = count_if(vec.begin(), vec.end(), maior_que);

    //-----otimizar I/O (colocar no início do main)-----
    // ios_base::sync_with_stdio(false);
    // cin.tie(NULL);
    // depois disso NÃO misturar cin/cout com scanf/printf
    // usar '\n' em vez de endl (endl dá flush e é lento)
    return 0;
}


// ordenar struct

struct Aresta {
    int u, v;
    ll c;

    bool operator<(const Aresta& other) const {
        if(c < other.c){
            return true;
        }
        return false;
    }
};
