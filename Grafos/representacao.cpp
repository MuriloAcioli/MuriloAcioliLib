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



// mapeamento de estados 2d -> 1d (tecnica de id)

const int MAXSZ = 1e6 + 5; // N * W
int n, w;

// u e 1-indexed (1..N), d e 0-indexed (0..W-1)
int getId(int u, int d, int w){
    return (u - 1) * w + d;
}

// para recuperar o par original dentro da busca:
// int u = (id / w) + 1;
// int d = id % w;

vector<int> adj[MAXSZ];

void addEdge2D(int u1, int d1, int u2, int d2, int w_dias){
    int u_id = getId(u1, d1, w_dias);
    int v_id = getId(u2, d2, w_dias);
    adj[u_id].push_back(v_id);
}
