const int MAXN = 1e5 + 5; // Defina um valor para MAXN
vector<int> adj[MAXN];    // A lista de adjacência precisa estar declarada globalmente
int dist[MAXN];

void bfs(int b){
    // Preenche o array de distâncias com -1 (indicando não visitado)
    memset(dist, -1, sizeof(dist));
    
    dist[b] = 0; // Distância para si mesmo é 0
    queue<int> q;
    q.push(b);

    while(!q.empty()){
        int u = q.front(); q.pop();

        for(int v : adj[u]){
            if(dist[v] == -1){ // Se o vizinho ainda não foi visitado
                dist[v] = dist[u] + 1; // A distância dele é a minha + 1
                q.push(v);
            }
        }
    }
}

//complexidade O(V + E)

//bfs em grid

char grid[MAXN][MAXN];
bool vis[MAXN][MAXN];

int dx[] = {0, 0, 1, -1};
int dy[] = {1, -1, 0, 0};

bool inRange(int x, int y){
    return x >= 0 && x < n && y >= 0 && y < m;
}

void bfs(){
    queue<pii>q;
    memset(vis, false, sizeof(vis));
    vis[0][0] = true;
    q.push({0, 0});
    int d = 0;
    while(!q.empty()){
        auto [x, y] = q.front(); q.pop();
        for(int i = 0; i<4; i++){
            int ax = x + dx[i], ay = y + dy[i];
            if(inRange(ax, ay) && !vis[ax][ay] && grid[ax][ay] == '.'){
                vis[ax][ay] = true;
                q.push({ax, ay});
            }
        }
    }

    //------ BFS Multisource ------

    //Seja um grafo com K vertices marcados
    //Dizer pra cada vertice a menor distancia até um vertice marcado

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
vector<int> adj[MAXN];
int dist[MAXN];

void multisource_bfs(const vector<int>& sources) {
    memset(dist, -1, sizeof(dist));
    queue<int> q;

    // 1. Inicia todas as fontes com distância 0 e coloca-as na fila
    for (int s : sources) {
        dist[s] = 0;
        q.push(s);
    }

    // 2. BFS padrão a partir de todas as origens simultaneamente
    while (!q.empty()) {
        int u = q.front(); 
        q.pop();

        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
}
}
