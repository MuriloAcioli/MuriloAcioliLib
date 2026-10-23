/*
 * BELLMAN-FORD
 * 
 * - Objetivo: Encontrar o menor caminho a partir de uma origem em grafos que podem conter pesos negativos.
 * - Ideia Central: Relaxa todas as arestas do grafo N-1 vezes, pois um caminho simples tem no máximo N-1 arestas.
 * - Deteção de Ciclo Negativo: Após N-1 iterações o menor caminho teórico já foi atingido. Se ao rodar mais uma
 *   iteração alguma distância ainda diminuir, significa que existe um ciclo de peso negativo.
 * - Complexidade: O(V * E)
 */

// Inicializar as distâncias
vector<ll> dist(n, INF);                     // Define a distância de todos os nós como infinito
dist[s] = 0;                                 // A distância do nó de origem 's' para ele próprio é 0

// Bellman-Ford
for(int rep = 0; rep < n - 1; rep++)         // Corre N-1 iterações
    for(auto [u, v, w] : edges)              // Percorre todas as arestas do grafo (origem u, destino v, peso w)
        dist[v] = min(dist[v], dist[u] + w); // Relaxamento: tenta melhorar a distância até 'v' passando por 'u'

//Ciclo negativo?
for(auto [u, v, w] : edges)                  // Executa mais uma iteração sobre todas as arestas
    if(dist[v] > dist[u] + w)                // Se a distância ainda for capaz de diminuir
        cicloNegativo = true;                // Confirma-se a presença de um ciclo negativo


//-----------------------------------------------------------------------------------


/*
 * BELLMAN-FORD COM RECONSTRUÇÃO DE CICLO NEGATIVO
 *
 * - Arestas: guardadas em vector<Edge>. Têm de ser DIRECIONADAS (aresta negativa bidirecional já é ciclo negativo).
 * - dist começa com 0 em todos os nós (e não INF): acha ciclo negativo em qualquer parte do grafo, não só
 *   nos alcançáveis de 's', e evita INF + w estourar.
 * - Roda N iterações. Se na N-ésima ainda houve relaxamento, existe ciclo negativo.
 * - 'last' (último nó relaxado na N-ésima iteração) é alcançado pelo ciclo, mas pode NÃO estar nele.
 *   Voltar N vezes pelos pais garante cair dentro do ciclo.
 * - Se uma iteração não relaxar nada, para: não há ciclo negativo.
 * - Só ciclos alcançáveis de 's': dist = INF, dist[s] = 0 e pular arestas com dist[u] == INF.
 * - Complexidade: O(V * E)
 */

struct Edge {
    int u, v;                                // Origem e destino (direcionada)
    ll w;                                    // Peso (pode ser negativo)
};

vector<Edge> edges;                          // Todas as arestas do grafo

vector<int> find_negative_cycle(int n){      // Retorna o ciclo, ou vazio se não existir
    vector<ll> dist(n + 1, 0);               // Tudo 0: qualquer nó pode ser início do ciclo
    vector<int> parent(n + 1, -1);           // parent[v] = nó de onde veio a última melhora de v
    int last = -1;                           // Último nó relaxado na iteração atual

    for(int rep = 0; rep < n; rep++){        // N iterações (a última serve de detecção)
        last = -1;                           // Zera: só interessa o da última iteração
        for(auto [u, v, w] : edges){         // Percorre todas as arestas
            if(dist[u] + w < dist[v]){       // Relaxamento: achou caminho melhor até v
                dist[v] = dist[u] + w;       // Atualiza a distância
                parent[v] = u;               // Guarda de onde veio
                last = v;                    // Marca v como o último relaxado
            }
        }
        if(last == -1){                      // Nada mudou nesta iteração
            return {};                       // Sem ciclo negativo
        }
    }

    for(int i = 0; i < n; i++){              // Volta N vezes pelos pais
        last = parent[last];                 // Após N passos, 'last' está dentro do ciclo
    }

    vector<int> cycle;                       // Vai guardar o ciclo
    int cur = last;                          // Começa em um nó garantidamente do ciclo
    do {
        cycle.push_back(cur);                // Adiciona o nó
        cur = parent[cur];                   // Anda para o pai
    } while(cur != last);                    // Para ao fechar o ciclo
    cycle.push_back(last);                   // Repete o primeiro no fim (ex.: 2 5 3 2)

    reverse(begin(cycle), end(cycle));       // Pais andam para trás, então inverte para ficar na ordem do caminho
    return cycle;
}



// ----------------------------------
// codigo pra acahr o maior caminho
// ----------------------------------
// e tambem achar um ciclo e ver se passa pelo ciclo no caminho de 1 até n usando dfs.

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

struct edge{
    ll u,v,w;
};

const ll maxn = 3e3;
vector<ll> adj[maxn];
const ll inf = 1e15;
bool vis[maxn];

void dfs(ll u){
    vis[u] = true;
    for(ll v : adj[u]){
        if(!vis[v]){
            dfs(v);
        }
    }
}

ll n,m;

bool dfs2(ll u, ll p = -1){
    if(u==n){
        return true;
    }
    for(ll v : adj[u]){
        if(p!=v){
            return dfs2(v, u);
        }
    }
    return false;
}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>n>>m;

    vector<edge> edges;

    while(m--){
        ll u,v,w;
        cin>>u>>v>>w;
        adj[u].push_back(v);
        edges.push_back({u,v,w});
    }

    vector<ll> dist(n+1, -inf);
    dist[1] = 0;


    for(int rep = 0; rep < n - 1; rep++){
        for(auto [u, v, w] : edges){
            if(dist[u]==-inf){
                continue;
            }
            dist[v] = max(dist[v], dist[u] + w);
        }
    }

    bool ciclo = false;
    ll v_ciclo = 0;
    for(auto [u, v, w] : edges){
        if(dist[v] < dist[u] + w){
            if(dist[u]==-inf){
                continue;
            }
            ciclo = true;
            if(!vis[v]){
                dfs(v);
            }
        }
    }

    if(!ciclo){
        cout<<dist[n];
    }
    else{ 
        if(vis[n]){
            cout<<-1;
        }
        else{
            cout<<dist[n];
        }
    }

    return 0;
}
