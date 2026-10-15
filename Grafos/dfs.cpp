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




// =============================================================================
// DFS EM GRID (Busca em Profundidade em Matriz / Labirinto)
// =============================================================================
// COMPLEXIDADE: O(R * C) -> Linhas * Colunas.
// USO CLÁSSICO: Contar "ilhas" (Connected Components), Flood Fill, labirintos.
// =============================================================================

const int MAXR = 1005;
const int MAXC = 1005;

char grid[MAXR][MAXC];    // Nosso mapa em 2D (ex: '#' pra parede, '.' pra caminho)
bool visGrid[MAXR][MAXC]; // Array de visitados (o passaporte versão 2D)
int R, C;                 // Limites da matriz (quantidade de linhas e colunas)

// Vetores de direção: Cima, Baixo, Esquerda, Direita
// Dica de ouro: facilita MUITO para não precisar escrever 4 'ifs' diferentes!
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

// Função auxiliar para saber se posso pisar na próxima célula
bool valido(int x, int y) {
    // Se saiu das bordas do mapa, não pode!
    if (x < 0 || x >= R || y < 0 || y >= C) return false;
    // Se já foi visitado, não pode!
    if (visGrid[x][y]) return false;
    // Se for uma parede/obstáculo, não pode!
    if (grid[x][y] == '#') return false; 
    
    return true;
}

void dfsGrid(int x, int y) {
    // 1. Acabei de pisar na célula (x, y), carimbo o passaporte!
    visGrid[x][y] = true;

    // 2. Olho para os 4 lados usando nossos vetores de direção
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        // 3. Se a célula vizinha for válida, eu mergulho nela!
        if (valido(nx, ny)) {
            dfsGrid(nx, ny);
        }
    }
}


//-------------------------------------------------------
//------- Encontrar ciclos usando DFS em GRID -----------
//-------------------------------------------------------
// USO CLÁSSICO: Descobrir se dá para dar uma volta completa no grid
// passando apenas por células de uma mesma cor/tipo (Ex: Codeforces 510B).
//-------------------------------------------------------

// px e py guardam de onde eu acabei de vir (o "pai"), para não voltar dando ré!
bool dfsCicloGrid(int x, int y, int px = -1, int py = -1) {
    // 1. Marca a célula atual como visitada
    visGrid[x][y] = true; 

    // 2. Olha para os 4 lados
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        // Verifica se tá dentro do mapa e se pertence ao mesmo componente (ex: mesma letra)
        if (nx >= 0 && nx < R && ny >= 0 && ny < C && grid[nx][ny] == grid[x][y]) {
            
            // 3. Se o vizinho JÁ FOI VISITADO e NÃO É DE ONDE EU VIM...
            if (visGrid[nx][ny]) {
                if (nx != px || ny != py) {
                    return true; // Bateu em si mesmo: ACHOU CICLO!
                }
            } 
            // 4. Se não foi visitado, continua a busca informando que eu (x, y) sou o pai
            else {
                if (dfsCicloGrid(nx, ny, x, y)) {
                    return true; // Se o filho achou ciclo, repasso o "true" pra cima
                }
            }
        }
    }

    return false; // Beco sem saída, não formou ciclo por este caminho
}

/*
// EXEMPLO DE USO NA MAIN (Procurando ciclos em qualquer lugar do grid):
int main() {
    cin >> R >> C;
    for(int i = 0; i < R; i++) {
        for(int j = 0; j < C; j++) {
            cin >> grid[i][j];
        }
    }

    bool tem_ciclo = false;

    // Precisa testar partir de TODAS as células que ainda não foram visitadas
    // pois o grid pode estar dividido em vários pedaços (componentes desconexos)
    for(int i = 0; i < R; i++) {
        for(int j = 0; j < C; j++) {
            if(!visGrid[i][j]) {
                if(dfsCicloGrid(i, j)) {
                    tem_ciclo = true;
                    break;
                }
            }
        }
        if(tem_ciclo) break;
    }

    if(tem_ciclo) cout << "Yes\n";
    else cout << "No\n";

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


//-----------------------------------------------------------
//----- usando backtracking para marcar um caminho na dfs----
//------ marcando o diametro --------------------------------

//aux é o tamanho do diametro
bool dfs2(ll u, ll aux, ll dist = 0){
    vis[u] = true;
 
    vertices.push_back(u);
    
    pll res = {dist, u};
    
    if(dist==aux){
        return true;
    }
 
    for(ll v : adj[u]){
        if(!vis[v]){
            if(dfs2(v, aux, dist+1)){
                return true;
            }
        }
    }
 
    vis[u] = false;
    vertices.pop_back();
    return false;
 
}
