vector<int> sdj[maxn];
//lista de adjacência
bool visitou[maxn]; //false pra todos

void dfs(int u){
  visitou[u] = true;
  for(int v: adj[u]){
    if(!vis[v]) dfs(v);
  }
}

//complexidade: O(V + E)
//vertices + edges



// =============================================================================
// DFS - DEPTH-FIRST SEARCH (Busca em Profundidade)
// =============================================================================
// COMPLEXIDADE: O(V + E) -> Vértices + Arestas.
// USO CLÁSSICO: Achar componentes conectados, detectar ciclos, Topological Sort.
// =============================================================================

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

vector<int> adj[MAXN]; // Lista de adjacência (o mapa)
bool vis[MAXN];        // Array de visitados (o passaporte carimbado)

// A função recursiva da DFS
void dfs(int u) {
    // 1. Acabei de chegar na cidade 'u', carimbo o passaporte!
    vis[u] = true;
    cout << "Visitando nó: " << u << "\n"; // Apenas para debug

    // 2. Olho para todas as estradas que saem de 'u'
    for (int v : adj[u]) {
        // 3. Se eu ainda não visitei a cidade 'v', eu mergulho nela!
        if (!vis[v]) {
            dfs(v); // <- Aqui a mágica acontece. Ele pausa o 'u' e vai pro 'v'.
        }
    }
}

/*
// EXEMPLO DE USO NA MAIN:
int main() {
    int n, m; // n nós, m arestas
    cin >> n >> m;
    for(int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u); // Tira essa linha se o grafo for DIRECIONADO
    }
    
    // Dispara a DFS a partir do nó 1
    dfs(1);
    return 0;
}
*/



//----------------------------------------------
//------- encontrar ciclos usando DFS ----------
//----------------------------------------------



const int MAXN = 2e5 + 5;     // Limite máximo do número de vértices
vector<int> adj[MAXN];        // Lista de adjacência
bool vis[MAXN];               // Registra quais vértices já foram visitados
vector<int> cycle;            // Guardará os vértices que formam o ciclo[cite: 68]

// Convenção do retorno da DFS:
// -1  : nenhum ciclo encontrado neste caminho[cite: 68]
// -2  : ciclo encontrado e reconstrução já concluída[cite: 68]
// >= 0: ID do vértice onde o ciclo fecha (início do ciclo)[cite: 68]

int dfs(int u, int p) {
    if (vis[u]) return u;     // Se já foi visitado, fechou o ciclo! Retorna o ID do nó[cite: 68].
    vis[u] = true;            // Marca o nó atual como visitado[cite: 68]

    for (int v : adj[u]) if (v != p) {  // Percorre os vizinhos ignorando o pai (nó de onde veio)[cite: 68]
        int ret = dfs(v, u);            // Chamada recursiva para o vizinho[cite: 68]

        if (ret == -2) return -2;       // O ciclo já foi completamente montado, apenas encerra[cite: 68]
        if (ret != -1) {                // Encontrou um ciclo e está voltando pela pilha de recursão[cite: 68]
            cycle.push_back(u);         // Guarda o vértice atual na lista do ciclo[cite: 68]
            if (u == ret) return -2;    // Chegou no nó onde o ciclo começou -> encerra a reconstrução[cite: 68]
            else return ret;            // Continua subindo e retornando o nó de origem do ciclo[cite: 68]
        }
    }

    return -1;                          // Nenhum ciclo encontrado a partir deste caminho[cite: 68]
}




//-------------------------------------------------------
//codigo meu pra calcular diametro de arvore usando dfs:
//-------------------------------------------------------


#include<bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
vector<int> adj[MAXN];

pair<int,int> dfs(int u, int pai = -1, int dist = 0){

    pair<int, int> res = {dist,u};

    for(int v : adj[u]){
        if(pai!=v){
            res = max(res, dfs(v, u, dist+1));
        }
    }

    return res;

}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin>>n;

    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    //dfs pra achar o ultimo vertice

    int vertice = dfs(1).second;

    //dfs pra calc a distancia do ultimo vertice ate a outra ponta

    int distancia = dfs(vertice).first;

    cout<<distancia<<"\n";

    return 0;
}
