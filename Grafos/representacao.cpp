//basico de grafos:

//matriz de adjacências (sem peso)

const int maxz = 1e3 + 5;
bool g[maxz][maxz];

void add_edge(int u, int v){
  g[u][v] = 1;
}

void remove_edge(int u, int v){
  g[u][v] = 0;
}

//matriz de adjacências (com peso)

const int MAXSZ = 1e3 + 5;
const int INF = 2e9;
int g[MAXSZ][MAXSZ];

void init(){
    for(int i = 0; i<n; i++){
        for(int j = 0; j<n; j++){
            g[i][j] = INF;
        }
    }
}

//INF significa que nao tem conexao
//nao pode ser zero pq pode ter peso zero

void addEdge(int u, int v, int w){
    g[u][v] = w;
  //w é o peso
}

void removeEdge(int u, int v, int w){
    g[u][v] = INF;
}

//lista de adjacências

//sem peso

const int MAXSZ = 1e3 + 5;
int n, m;

vector<int> adj[MAXSZ];

void addEdge(int u, int v){
    adj[u].push_back(v);
}

//com peso

#define pii pair<int, int>
const int MAXSZ = 1e3 + 5;
int n, m;

vector<pii> adj[MAXSZ];

void addEdge(int u, int v, int w){
    adj[u].push_back({v, w});
}
