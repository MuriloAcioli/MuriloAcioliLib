#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== PRIORITY QUEUE =====================
// heap: acesso rápido ao MAIOR elemento (por padrão)
//   push: O(log N)   pop: O(log N)   top: O(1)
// não percorre, não acessa o meio, não remove elemento arbitrário

int main(){
    //-----max-heap (padrão)-----
    priority_queue<int> pq;
    pq.push(5);
    pq.push(1);
    pq.push(8);
    int topo = pq.top();                // 8 (o maior)
    pq.pop();                           // remove o 8 (pop NÃO devolve)
    bool vazia = pq.empty();
    int sz = pq.size();
    // top()/pop() em heap vazio = RE. checar !pq.empty()
    // não existe clear(): esvazie com while(!pq.empty()) pq.pop();
    //                     ou pq = priority_queue<int>();

    //-----min-heap-----
    priority_queue<int, vector<int>, greater<int> > mpq;
    mpq.push(5); mpq.push(1); mpq.push(8);
    // mpq.top() = 1

    //-----truque: min-heap com sinal negativo-----
    priority_queue<int> neg;
    neg.push(-5); neg.push(-1);
    int menor = -neg.top();             // 1

    //-----com pair (compara first, depois second)-----
    priority_queue<pair<int,int> > pp;
    pp.push({3, 10});
    pp.push({3, 20});
    pp.push({1, 99});
    // pp.top() = (3,20)
    // min-heap de pair:
    priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > mpp;

    //-----Dijkstra (uso clássico)-----
    int n = 5;
    vector<vector<pair<int,int> > > adj(n);   // {vizinho, peso}
    vector<ll> dist(n, LLONG_MAX);
    priority_queue<pair<ll,int>, vector<pair<ll,int> >, greater<pair<ll,int> > > dj;
    dist[0] = 0;
    dj.push({0, 0});                    // {distância, vértice}
    while(!dj.empty()){
        auto [d, u] = dj.top(); dj.pop();
        if(d > dist[u]) continue;       // entrada velha, ignora
        for(auto [w, c] : adj[u]){
            if(dist[u] + c < dist[w]){
                dist[w] = dist[u] + c;
                dj.push({dist[w], w});
            }
        }
    }
    // O((V + E) log V)

    //-----comparador customizado (struct)-----
    struct Tarefa { int prazo, valor; };
    struct cmp {
        bool operator()(const Tarefa &a, const Tarefa &b) const {
            return a.valor < b.valor;   // INVERTIDO: true = "a tem MENOR prioridade"
        }                               // aqui sai primeiro o de maior valor
    };
    priority_queue<Tarefa, vector<Tarefa>, cmp> pt;
    pt.push({2, 50});
    pt.push({1, 80});
    // pt.top().valor = 80

    //-----com lambda-----
    auto f = [](const pair<int,int> &a, const pair<int,int> &b){
        return a.second > b.second;     // min-heap pelo second
    };
    priority_queue<pair<int,int>, vector<pair<int,int> >, decltype(f)> pl(f);
    pl.push({1, 5}); pl.push({2, 3});
    // pl.top() = (2,3)

    //-----construir a partir de vetor em O(N)-----
    vector<int> v = {4, 2, 9, 1};
    priority_queue<int> from_v(v.begin(), v.end());

    //-----remoção preguiçosa (lazy deletion)-----
    // heap não remove do meio. guarde um "removido[]" e ao dar top(),
    // descarte enquanto o topo estiver marcado como removido.
    // ou use set/multiset (log N para tudo, mas mais lento)
    return 0;
}
