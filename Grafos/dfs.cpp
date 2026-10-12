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
