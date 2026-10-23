/*
 * FLOYD-WARSHALL (All-Pairs Shortest Path)
 * 
 * - Objetivo: Encontrar a menor distância entre TODOS os pares de vértices (u, v).
 * - Ideia Central: Na K-ésima iteração, gera os menores caminhos entre pares (u, v)
 *   que passam somente por um subconjunto de vértices {1, 2, ..., K}.
 * - Arestas Múltiplas: Se existir mais de uma aresta ligando dois vértices, pega-se a de menor custo.
 * - Complexidade: O(V^3)
 */

void floyd_warshall(){

    //dist[i][j]=0 para i=j  // Base: a distância de um nó para ele mesmo é 0

    for(int k=1;k<=n;k++){                       // Vértice intermediário K (deve ficar no loop mais externo)
        for(int u=1;u<=n;u++){                   // Vértice de origem (u)
            for(int v=1;v<=n;v++){               // Vértice de destino (v)

                // Testa se ir de 'u' até 'v' passando por 'k' é mais barato do que o caminho atual
                dist[u][v]=min(dist[u][v],dist[u][k]+dist[k][v]);
            }
        }
    }
}


//---- meu codigo numa questao
//--------------------------------

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pll;

ll n,m,q;
const ll inf = 1e15;
const ll maxn = 505;

ll dist[maxn][maxn];

void floyd_warshall(){
    for(int k=1;k<=n;k++){
        for(int u=1;u<=n;u++){
            for(int v=1;v<=n;v++){
                dist[u][v]=min(dist[u][v],dist[u][k]+dist[k][v]);
            }
        }
    }
}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>n>>m>>q;
    
    for(ll i=1;i<=n;i++){
        for(ll j=1;j<=n;j++){
            dist[i][j] = inf;
        }
        dist[i][i] = 0;
    }

    while(m--){
        ll u,v,w;
        cin>>u>>v>>w;
        dist[u][v] = min(dist[u][v], w);
        dist[v][u] = min(dist[v][u], w);
    }

    floyd_warshall();

    while(q--){
        ll a,b;
        cin>>a>>b;
        ll value = dist[a][b];
        if(value==inf){
            cout<<-1<<"\n";
        }
        else{
            cout<<value<<"\n";
        }
    }

    return 0;
}
