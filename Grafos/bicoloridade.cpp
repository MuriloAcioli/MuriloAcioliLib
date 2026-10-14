vector<ll>adj[maxz];
vector<bool> vis(maxz), color(maxz);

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



//------ EXEMPLO NA MAIN --------



int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>n>>m;
    for(ll i=0;i<m;i++){
        ll u,v;
        cin>>u>>v;
        addEdge(u,v);
    }

    // rodar a dfs em todos os i pra ter
    // o relatório completo.
    
    for(ll i=1;i<=n;i++){
        if(!vis[i] && !dfs(i)){
            cout<<"IMPOSSIVEL";
            return 0;
        }
    }

        cout<<"POSSIVEL"<<"\n";
        vector<ll> l;
        vector<ll> r;
        for(ll i=1;i<=n;i++){
            if(color[i]==false){
                l.push_back(i);
            }
            else{
                r.push_back(i);
            }
        }
        cout<<l.size()<<" "<<r.size()<<"\n";
        for(auto i : l){
            cout<<i<<" ";
        }
        cout<<"\n";
        for(auto i : r){
            cout<<i<<" ";
        }
        cout<<"\n";
    
    return 0;
}
