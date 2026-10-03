#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== SET =====================
// conjunto de elementos ÚNICOS e ORDENADOS (árvore balanceada)
//   insert, erase, find, count, lower_bound: O(log N)
// multiset: aceita repetidos
// unordered_set: hash, O(1) médio, sem ordem

int main(){
    set<int> s;

    //-----inserir-----
    s.insert(5);
    s.insert(3);
    s.insert(5);                        // ignorado (já existe)
    // s = {3, 5}
    auto res = s.insert(7);             // res.second = true se inseriu de fato

    //-----verificar existência-----
    bool tem = s.count(3);              // 0 ou 1
    auto it = s.find(3);                // s.end() se não achar
    if(it != s.end()) cout << "achou " << *it << "\n";

    //-----remover-----
    s.erase(5);                         // por valor, O(log N)
    s.erase(s.find(3));                 // por iterador, O(1) amortizado
    // erase(it) com it == end() é comportamento indefinido!

    //-----percorrer (em ordem crescente)-----
    s = {1, 3, 5, 7, 9};
    for(int x : s) cout << x << " ";
    cout << "\n";

    //-----menor e maior-----
    int mn = *s.begin();                // menor
    int mx = *s.rbegin();               // maior
    // outra forma do maior: *prev(s.end())
    s.erase(s.begin());                 // remove o menor
    s.erase(prev(s.end()));             // remove o maior

    //-----lower_bound / upper_bound (USE O MEMBRO!)-----
    s = {1, 3, 5, 7, 9};
    auto l = s.lower_bound(5);          // primeiro >= 5   -> 5   O(log N)
    auto u = s.upper_bound(5);          // primeiro >  5   -> 7
    // lower_bound(s.begin(), s.end(), x) (versão da <algorithm>) é O(N)
    // em set, pois iterador de set não é de acesso aleatório. SEMPRE s.lower_bound(x)
    if(l == s.end()) cout << "nao existe\n";

    //-----maior elemento <= x (predecessor)-----
    int x = 6;
    auto p = s.upper_bound(x);          // primeiro > x
    if(p != s.begin()){
        p--;                            // agora é o maior <= x
        cout << *p << "\n";             // 5
    }
    // maior elemento < x: use lower_bound(x) e depois --

    //-----next e prev-----
    auto a = s.find(5);
    auto ant = prev(a);                 // elemento anterior
    auto prox = next(a);                // próximo elemento
    // cuidado com os limites (begin / end)

    //-----remover enquanto percorre-----
    for(auto i = s.begin(); i != s.end(); ){
        if(*i % 3 == 0) i = s.erase(i); // erase devolve o próximo iterador
        else i++;
    }

    //-----tamanho-----
    int sz = s.size();                  // O(1)
    bool vazio = s.empty();
    s.clear();

    //-----ordem decrescente-----
    set<int, greater<int> > desc;
    desc.insert(1); desc.insert(5);     // percorre: 5, 1

    //-----set de pair-----
    set<pair<int,int> > sp;
    sp.insert({2, 10});
    sp.insert({2, 5});
    sp.insert({1, 99});
    // ordem: (1,99) (2,5) (2,10)  -> compara first e depois second
    // truque: lower_bound({2, -INF}) pega primeiro com first >= 2
    auto q = sp.lower_bound({2, INT_MIN});

    //-----multiset-----
    multiset<int> ms;
    ms.insert(4); ms.insert(4); ms.insert(2);
    // ms = {2, 4, 4}
    int c = ms.count(4);                // 2   (O(log N + c))
    ms.erase(ms.find(4));               // remove SÓ UMA ocorrência
    ms.erase(4);                        // remove TODAS as ocorrências
    // muito usado p/ "menor/maior de uma janela" com remoção

    //-----unordered_set-----
    unordered_set<int> us;
    us.insert(3);
    bool t = us.count(3);               // O(1) médio
    // sem ordem, sem lower_bound. mesmo risco de anti-hash do unordered_map

    //-----remover duplicatas de um vetor usando set-----
    vector<int> v = {3, 1, 3, 2, 1};
    set<int> tmp(v.begin(), v.end());
    v.assign(tmp.begin(), tmp.end());   // {1, 2, 3}  O(N log N)

    //-----contar quantidade de elementos < x-----
    // distance(s.begin(), s.lower_bound(x)) é O(N) em set!
    // para isso precisa de pb_ds (order_statistics_tree) ou BIT
    return 0;
}
