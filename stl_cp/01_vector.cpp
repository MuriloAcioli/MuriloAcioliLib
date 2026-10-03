#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== VECTOR =====================
// array dinâmico, acesso contínuo na memória. o container mais usado.

int main(){
    //-----declaração e inicialização-----
    vector<int> v;                    // vazio
    vector<int> a(5);                 // 5 elementos, todos 0
    vector<int> b(5, 7);              // 5 elementos, todos 7
    vector<int> c = {3, 1, 4, 1, 5};  // lista de valores
    vector<int> d(c);                 // cópia  O(N)

    //vetor 2D (matriz n x m, inicializada com 0)
    int n = 3, m = 4;
    vector<vector<int> > mat(n, vector<int>(m, 0));
    mat[1][2] = 9;

    //lista de adjacência de grafo (muito comum)
    vector<vector<int> > adj(n);
    adj[0].push_back(1);   // aresta 0 -> 1

    //-----adicionar / remover no final-----
    v.push_back(10);       // O(1) amortizado
    v.emplace_back(20);    // igual, mas constrói direto (útil p/ pair)
    v.pop_back();          // remove o último, O(1)

    //-----acesso-----
    int primeiro = v.front();   // v[0]
    int ultimo   = v.back();    // v[size-1]
    // v[i] não checa limites. v.at(i) checa (lança exceção), mas é mais lento

    //-----tamanho-----
    int sz = v.size();     // CUIDADO: size() é unsigned
                           // v.size() - 1 com vetor vazio vira número gigante!
                           // use (int)v.size() - 1
    bool vazio = v.empty();
    v.clear();             // esvazia, O(N)

    //-----resize / assign-----
    v.resize(10);          // muda o tamanho (novos elementos = 0)
    v.resize(10, -1);      // novos elementos = -1
    v.assign(5, 0);        // substitui tudo por 5 zeros
    v.reserve(1000000);    // reserva memória (não muda size), evita realocação

    //-----insert (O(N), evite em loop)-----
    v = {1, 2, 3, 4, 5};
    v.insert(v.begin() + 2, 99);       // {1,2,99,3,4,5}
    v.insert(v.end(), c.begin(), c.end()); // concatena c no final

    //-----erase (O(N))-----
    v.erase(v.begin() + 2);                 // remove índice 2
    v.erase(v.begin() + 1, v.begin() + 4);  // remove índices 1 a 3 (fim exclusivo)

    //-----percorrer-----
    for(int i = 0; i < (int)v.size(); i++) cout << v[i] << " ";
    for(int x : v) cout << x << " ";        // cópia de cada elemento
    for(int &x : v) x *= 2;                 // & para MODIFICAR
    for(auto &x : v) cout << x << " ";
    for(auto it = v.begin(); it != v.end(); it++) cout << *it << " ";
    cout << "\n";

    //-----comparação-----
    // == e < comparam lexicograficamente
    vector<int> p = {1,2,3}, q = {1,2,4};
    bool menor = p < q;    // true

    //-----swap-----
    p.swap(q);             // O(1), troca só os ponteiros internos

    //-----ler n elementos-----
    // int n; cin >> n; vector<int> x(n); for(auto &e : x) cin >> e;

    //-----passar para função-----
    // por referência: void f(vector<int> &v)         (não copia)
    // só leitura:     void f(const vector<int> &v)
    // por valor COPIA tudo, O(N)!

    //-----vector<bool>-----
    // é compactado em bits, mais lento e não retorna referência de verdade.
    // se der problema, use vector<char> ou vector<int>
    return 0;
}
