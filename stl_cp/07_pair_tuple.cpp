#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== PAIR / TUPLE =====================
// pair: 2 valores. tuple: N valores.
// ambos já vêm com comparação lexicográfica (==, <, >...)
// então funcionam direto em sort, set, map, priority_queue

int main(){
    //-----pair-----
    pair<int,int> p = {3, 5};
    pair<int,string> q = make_pair(1, "oi");
    int a = p.first;
    int b = p.second;
    p.first = 10;

    //-----comparação-----
    // compara first; se empatar, compara second
    pair<int,int> x = {1, 9}, y = {2, 0};
    bool menor = x < y;                 // true

    //-----vetor de pares-----
    vector<pair<int,int> > v = {{3,1}, {1,2}, {3,0}, {2,5}};
    sort(v.begin(), v.end());           // (1,2) (2,5) (3,0) (3,1)
    v.push_back({7, 7});
    v.emplace_back(8, 8);               // sem chaves

    //-----ordenar por second-----
    sort(v.begin(), v.end(), [](auto &a, auto &b){
        return a.second < b.second;
    });
    // desempate:  if(a.second != b.second) return a.second < b.second;
    //             return a.first < b.first;

    //-----truque: guardar valor + índice original-----
    vector<int> arr = {40, 10, 30};
    vector<pair<int,int> > vi;
    for(int i = 0; i < (int)arr.size(); i++) vi.push_back({arr[i], i});
    sort(vi.begin(), vi.end());         // vi[0].second = índice original do menor

    //-----structured bindings (C++17)-----
    for(auto &[val, idx] : vi) cout << val << " " << idx << "\n";
    auto [u, w] = p;

    //-----pair aninhado-----
    pair<int, pair<int,int> > t3 = {1, {2, 3}};
    int terceiro = t3.second.second;    // verboso, prefira tuple

    //-----tuple-----
    tuple<int,int,string> t = make_tuple(1, 2, "abc");
    tuple<int,int,int> t2 = {4, 5, 6};  // C++17 aceita assim
    int e0 = get<0>(t);                 // índice tem que ser constante
    string e2 = get<2>(t);
    get<1>(t) = 99;                     // modifica
    auto [i1, i2, i3] = t2;             // structured bindings

    //-----vetor de tuple (ordena por 1º, depois 2º, depois 3º)-----
    vector<tuple<int,int,int> > vt;
    vt.push_back({3, 1, 2});
    vt.emplace_back(1, 5, 5);
    sort(vt.begin(), vt.end());

    //-----tie: desempacotar e comparar-----
    int m, n;
    tie(m, n) = p;                      // m = p.first, n = p.second
    tie(m, n) = make_pair(n, m);        // swap via tie
    // comparar por critério próprio (ex: first desc, second asc):
    //   return tie(b.first, a.second) < tie(a.first, b.second);
    // ignorar um valor: tie(m, ignore) = p;

    //-----swap-----
    swap(x, y);

    //-----uso típico-----
    // arestas: vector<tuple<int,int,int>> {peso, u, v}; sort -> Kruskal
    // fila do Dijkstra: priority_queue<pair<ll,int>>
    // coordenadas: pair<int,int>
    // direções em grid:
    int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
    for(int d = 0; d < 4; d++){
        int nx = 0 + dx[d], ny = 0 + dy[d];
        (void)nx; (void)ny;
    }
    return 0;
}
