#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pll;

const ll maxn = 1e5 + 5;

// DSU: pai[x] = pai de x (a raiz aponta pra si mesma)
ll pai[maxn];
// tamanho[r] = tamanho do componente cuja raiz e r
ll tamanho[maxn];

// cada vertice comeca sozinho no seu proprio componente
void init(ll n){
    for(ll i=1;i<=n;i++){
        pai[i] = i;
        tamanho[i] = 1;
    }
}

// retorna a raiz de x, com compressao de caminho
ll find(ll x){
    if(pai[x]==x){
        return x;
    }
    return pai[x] = find(pai[x]);
}

// une os componentes de a e b
// true = estavam separados e foram unidos / false = ja estavam juntos (formaria ciclo)
bool unite(ll a, ll b){
    a = find(a);
    b = find(b);
    if(a!=b){
        // small to large: o menor sempre pendura no maior
        if(tamanho[a] < tamanho[b]){
            swap(a,b);
        }
        pai[b] = a;
        tamanho[a] += tamanho[b];
        return true;
    }
    return false;
}

struct Aresta{
    ll u,v,c;

    // ordena pelo custo (menor primeiro), assim o sort funciona sem comparador
    bool operator<(const Aresta& o) const{
        if(c < o.c){
            return true;
        }
        return false;
    }
};

// KRUSKAL (MST)
// 1) ordena as arestas pelo custo
// 2) percorre em ordem: se a aresta liga componentes diferentes, entra na MST
// 3) o DSU diz se forma ciclo: unite retorna false quando u e v ja estao no mesmo componente
// complexidade: O(M log M), por causa da ordenacao
ll kruskal(vector<Aresta>& arestas){
    // menor custo primeiro (guloso)
    sort(arestas.begin(), arestas.end());

    ll resp = 0;

    for(auto [u,v,c] : arestas){
        // so soma se a aresta conectou dois componentes diferentes
        if(unite(u,v)==true){
            resp += c;
        }
    }

    return resp;
}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    ll n,m;
    cin>>n>>m;

    // vertices numerados de 1 a n
    init(n);

    vector<Aresta> arestas;

    for(ll i=0;i<m;i++){
        ll u,v,c;
        cin>>u>>v>>c;
        arestas.push_back({u,v,c});
    }

    ll resp = kruskal(arestas);

    cout<<resp<<"\n";

    return 0;
}


//caso o grafo seja desconexo, retornar -1 :

ll kruskal(vector<Aresta>& arestas){
    sort(arestas.begin(), arestas.end());

    ll resp = 0;
    ll usadas = 0;

    for(auto [u,v,c] : arestas){
        if(unite(u,v)==true){
            resp += c;
            usadas++;
        }
    }

    // MST precisa de exatamente n-1 arestas; senao o grafo e desconexo
    if(usadas < n-1){
        return -1;
    }

    return resp;
}





// exemplo codigo




#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pll;

ll n,m;

const ll maxn = 1e5 + 5;

ll pai[maxn];
ll tamanho[maxn];

void init(ll n){
    for(ll i=1;i<=n;i++){
        pai[i] = i;
        tamanho[i] = 1;
    }
}

ll find(ll x){
    if(pai[x]==x){
        return x;
    }
    return pai[x] = find(pai[x]);
}

bool unite(ll a, ll b){
    a = find(a);
    b = find(b);
    if(a!=b){
        if(tamanho[a] < tamanho[b]){
            swap(a,b);
        }
        pai[b] = a;
        tamanho[a] += tamanho[b];
        return true;
    }
    return false;
}

struct edge{
    ll u,v,c;

    bool operator<(const edge& o) const{
        if(c<o.c){
            return true;
        }
        return false;
    }
};

ll kruskal(vector<edge>& arestas){
    sort(arestas.begin(), arestas.end());

    ll resp = 0;
    ll usadas = 0;

    for(auto [u,v,c] : arestas){
        if(unite(u,v)==true){
            resp += c;
            usadas++;
        }
    }

    if(usadas < n-1){
        return -1;
    }

    return resp;
}


int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>n>>m;

    init(n);

    vector<edge> arestas;

    for(int i=0;i<m;i++){
        ll u,v,w;
        cin>>u>>v>>w;
        arestas.push_back({u,v,w});
    }

    ll resp = kruskal(arestas);

    if(resp==-1){
        cout<<"IMPOSSIBLE";
    }
    else{
        cout<<resp;
    }

    return 0;
}
