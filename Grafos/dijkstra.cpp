//------------------------------------------
//------- DIJKSTRA QUADRÁTICO---------------
//--- MELHOR EM GRAFOS DENSOS --------------
//------------------------------------------
// O(V² + E)

void dijkstra_quadratico(int start){
    dist[start]=0;                             // Distância para a origem é 0[cite: 79]

    //uma iteração por vértice[cite: 79]
    for(int i=1;i<=n;i++){                     // Garante que tentará processar todos os n vértices[cite: 79]
        int cur=-1;                            // Armazena o nó não visitado de menor distância[cite: 79]

        for(int j=1;j<=n;j++){                 // Busca linear pelo nó de menor distância atual[cite: 79]
            if(!vis[j] && (cur==-1 || dist[j]<dist[cur])){ // Se não foi visitado e tem custo menor[cite: 79]
                cur=j;                         // Atualiza o candidato[cite: 79]
            }
        }

        if(dist[cur]==INF) break;              // Se o menor custo for infinito, os nós restantes são inalcançáveis[cite: 79]

        vis[cur]=true;                         // Marca o nó atual como processado[cite: 79]

        for(auto[viz,custo]:adj[cur]){          // Relaxamento das arestas: tenta melhorar a distância dos vizinhos[cite: 79]
            if(dist[viz]>dist[cur]+custo){     // Se passar por 'cur' for mais barato[cite: 79]
                dist[viz]=dist[cur]+custo;     // Atualiza a menor distância para 'viz'[cite: 79]
            }
        }
    }
}

//--------------------------------------------
//--------- DIJKSTRA OTIMIZADO ---------------
//--------------------------------------------
// O((V+E)log E)

void dijkstra(int start){

    dist[start]=0;                             // Distância inicial para a origem[cite: 80]
    priority_queue<pair<int,int>> pq;          // Max-heap padronizada do C++ (armazena {-dist, nó})[cite: 80]
    pq.push({0,start});                        // Insere a origem com custo 0[cite: 80]

    while(!pq.empty()){

        auto[total,cur] = pq.top();             // Pega o estado com menor custo acumulado[cite: 80]
        pq.pop();
        total=-total;                          // Inverte o sinal para recuperar o valor real da distância[cite: 80]

        if(dist[cur]<total) continue;          // Descarte (outdated): se já achou um caminho melhor para 'cur', ignora[cite: 80]

        for( auto[viz,custo] : adj[cur]){      // Percorre os vizinhos do nó atual[cite: 80]

            if(dist[viz]>total+custo){         // Relaxamento: achou um caminho mais curto para 'viz'[cite: 80]
                dist[viz]=total+custo;         // Atualiza a distância registrada[cite: 80]
                pq.push({-dist[viz],viz});     // Insere na fila com valor negativo para simular min-heap[cite: 80]
            }
        }
    }
}


//----------------------------------------------------------
//----- CONTAR OS K MENORES CAMINHOS DE START ATÉ FINISH----
//----------------------------------------------------------


#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pll;

ll n,m,k;
const ll maxn = 1e5 +5;

// cont[v] = quantas vezes v ja foi extraido da fila
// (a i-esima extracao de v e o i-esimo menor caminho ate v)
ll cont[maxn];
vector<pll> adj[maxn];

// custos dos k menores caminhos ate n, ja em ordem crescente
vector<ll> resp;

// K MENORES CAMINHOS (podem repetir vertices)
// Dijkstra normal, com duas mudancas:
//   1) no lugar de dist[v], cada vertice pode ser extraido ate k vezes
//   2) sem filtro de "so empurra se melhorou": todo caminho candidato entra na fila
void dijkstra(ll start){
    cont[start] = 0;
    priority_queue<pll> pq; // max-heap, entao guardamos o custo negativado
    pq.push({0,start});

    while(!pq.empty()){
        auto[total, cur] = pq.top();
        pq.pop();
        total= -total;

        // cur ja tem seus k menores caminhos: qualquer outro e pior, descarta
        if(cont[cur] == k){
            continue;
        }
        // essa extracao e o cont[cur]-esimo menor caminho ate cur
        cont[cur]++;

        // chegou no destino: guarda o custo (sai ja ordenado pela fila)
        if(cur==n){
            resp.push_back(total);
            // opcional: if(resp.size()==k) break;
        }

        // empurra todos os vizinhos, sem comparar com nenhuma dist
        // (cada vertice so expande k vezes, entao a fila fica limitada a k*m)
        for(auto[viz,custo] : adj[cur]){
            pq.push({-(total+custo), viz});
        }

    }

}


int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>n>>m>>k;

    for(int i=0;i<m;i++){
        ll u,v,w;
        cin>>u>>v>>w;
        adj[u].push_back({v,w});
    }

    dijkstra(1);

    for(auto i : resp){
        cout<<i<<" ";
    }

    return 0;
}
