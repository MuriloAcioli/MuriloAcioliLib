#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== STACK / QUEUE / DEQUE =====================
// stack e queue são "adaptadores": só expõem poucas operações, todas O(1)
// NÃO dá pra percorrer nem acessar por índice
// deque permite acesso por índice e inserção/remoção nas duas pontas

int main(){
    //-----stack (LIFO: último a entrar, primeiro a sair)-----
    stack<int> st;
    st.push(1);
    st.push(2);
    st.push(3);
    int topo = st.top();                // 3  (não remove)
    st.pop();                           // remove o 3 (pop NÃO devolve nada)
    bool vazia = st.empty();
    int sz = st.size();
    // top() / pop() em pilha vazia = comportamento indefinido (RE)
    // sempre checar !st.empty()

    //-----queue (FIFO: primeiro a entrar, primeiro a sair)-----
    queue<int> q;
    q.push(1);
    q.push(2);
    int frente = q.front();             // 1
    int tras = q.back();                // 2
    q.pop();                            // remove o da frente
    // esvaziar:  while(!q.empty()) q.pop();

    //-----BFS (uso clássico de queue)-----
    int n = 5;
    vector<vector<int> > adj(n);
    vector<int> dist(n, -1);
    queue<int> bfs;
    dist[0] = 0;
    bfs.push(0);
    while(!bfs.empty()){
        int u = bfs.front(); bfs.pop();
        for(int w : adj[u]){
            if(dist[w] == -1){
                dist[w] = dist[u] + 1;
                bfs.push(w);
            }
        }
    }

    //-----deque (fila de duas pontas)-----
    deque<int> dq;
    dq.push_back(1);
    dq.push_front(0);                   // dq = {0, 1}
    dq.pop_back();
    dq.pop_front();
    // dq.front(), dq.back(), dq[i] (acesso aleatório O(1)), dq.size(), dq.empty()
    // dq.begin() / dq.end() funcionam, então dá pra usar sort etc.

    //-----pilha monotônica: próximo maior elemento-----
    vector<int> v = {2, 1, 5, 3, 6};
    vector<int> prox(v.size(), -1);     // índice do próximo maior (-1 se não tem)
    stack<int> s;                       // guarda índices
    for(int i = 0; i < (int)v.size(); i++){
        while(!s.empty() && v[s.top()] < v[i]){
            prox[s.top()] = i;
            s.pop();
        }
        s.push(i);
    }
    // cada elemento entra e sai 1 vez -> O(N)

    //-----sliding window máximo com deque (janela de tamanho k)-----
    int k = 3;
    deque<int> w;                       // índices, valores em ordem decrescente
    vector<int> maxj;
    for(int i = 0; i < (int)v.size(); i++){
        while(!w.empty() && v[w.back()] <= v[i]) w.pop_back();
        w.push_back(i);
        if(w.front() <= i - k) w.pop_front();   // saiu da janela
        if(i >= k - 1) maxj.push_back(v[w.front()]);
    }
    // O(N)

    //-----stack/queue "manual" (às vezes mais rápido e permite percorrer)-----
    // use um vector como pilha: push_back, back, pop_back
    return 0;
}
