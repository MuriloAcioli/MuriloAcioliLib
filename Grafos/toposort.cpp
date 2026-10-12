#include <vector>
#include <queue>
#include <cstring> // Para o memset

using namespace std;

const int MAXN = 1e5 + 5;
#define pii pair<int, int>

vector<int> adj[MAXN];
int deg[MAXN]; // Grau de entrada (quantas setas chegam nele)
int n;

vector<int> toposort(vector<pii> &edges){
    memset(deg, 0, sizeof(deg));

    // Calcula o grau de entrada de cada nó baseado na lista de arestas
    for(auto [u, v]: edges){
        deg[v]++;
        // Importante: O código da imagem assume que o vetor 'adj' 
        // já foi preenchido anteriormente ou deve ser preenchido aqui.
        // Se 'adj' estiver vazio, a parte de baixo do código não vai andar.
        // Sugestão: adj[u].push_back(v); 
    }

    queue<int> q;
    // Adiciona na fila quem não tem dependência nenhuma (grau 0)
    for(int i = 1; i <= n; i++){
        if(deg[i] == 0) q.push(i);
    }

    vector<int> ord;
    while(!q.empty()){
        int u = q.front(); q.pop();
        ord.push_back(u);

        // Para cada vizinho, remove a dependência
        for(int v : adj[u]){
            deg[v]--;
            if(deg[v] == 0) q.push(v);
        }
    }

    // Se o tamanho da lista ordenada for diferente de N, existe um ciclo!
    // (Não dá pra ordenar se A depende de B e B depende de A)
    // if (ord.size() != n) ...
    
    return ord;
}
