vector<vector<int>>adj;
vector<bool>vis, color;

bool dfs(int v){
    vis[v] = true;
    for(int u: adj[v]){
        if(!vis[u]){
            color[u] = !color[v]; // Pinta o vizinho com a cor oposta
            if(!dfs(u)) return false;
        }
        else if(color[v] == color[u]) return false; // Se vizinho tem a mesma cor, deu ruim
    }
    return true;
}
