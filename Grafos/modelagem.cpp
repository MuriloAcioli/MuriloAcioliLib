/*
 * MODELAGEM DE ESTADOS (Dijkstra em Grafos Expandidos)
 * 
 * - Conceito: Quando o nó sozinho não guarda toda a informação necessária,
 *   definimos Estado = (vértice_atual, condição_atual).
 * - Camadas: Cada 'condição' (ex: quantidade de cupons usados) funciona como
 *   uma camada diferente do grafo.
 * - Transições por Aresta (u -> v com peso 'custo'):
 *     1. Sem cupom : (u, k) -> (v, k)     | peso = custo
 *     2. Com cupom : (u, k) -> (v, k + 1) | peso = custo / 2 (se k < 10)
 * - Vantagem: Permite usar o Dijkstra padrão apenas aumentando a dimensão
 *   da matriz de distâncias para dist[vértice][estado].
 */

#include <bits/stdc++.h>
using namespace std;

// Fila de prioridade armazena tuplas no formato: {-distancia, vertice, cupons_usados}
void dijkstra_estados() {

    while(!pq.empty()){
        auto [total, cur, cupons] = pq.top();   // Retorna o estado atual de menor custo
        pq.pop();
        total = -total;                         // Desfaz o valor negativo usado no max-heap

        if(total > dist[cur][cupons]) continue; // Se já encontrou um caminho melhor para este estado, ignora

        for (auto [viz, custo] : adj[cur]){
            
            // Transição 1: Viajar sem usar cupom (permanece no mesmo número de cupons)
            if(dist[viz][cupons] > total + custo){
                dist[viz][cupons] = total + custo;
                pq.push({-dist[viz][cupons], viz, cupons});
            }

            // Transição 2: Viajar usando cupom (muda para a camada de cupons + 1)
            if(cupons < 10 && dist[viz][cupons+1] > total + custo / 2){
                dist[viz][cupons+1] = total + custo / 2;
                pq.push({-dist[viz][cupons+1], viz, cupons+1});
            }
        }
    }



    // meu codigo de flight discount pra limite de 1 cupom:

    #include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pll;

ll n,m;
const ll maxn = 1e5 + 5;

const ll inf = 1e15;

vector<pll> adj[maxn];
ll dist[maxn][10];

struct estado{
    ll total,cur,cupons;

    bool operator < (const estado& outro) const{
        if(total < outro.total){
            return true;
        }
        return false;
    }

};

void dijkstra(ll start){
    dist[start][0] = 0;
    priority_queue<estado> pq;
    pq.push({0, start, 0});

    while(!pq.empty()){
        auto [total, cur, cupons] = pq.top();
        pq.pop();
        total = -total;

        if(total > dist[cur][cupons]){
            continue;
        }

        for(auto [viz, custo] : adj[cur]){
            if(dist[viz][cupons] > total+custo){
                dist[viz][cupons] = total+custo;
                pq.push({-dist[viz][cupons], viz, cupons});
            }

            if(cupons<1 && dist[viz][cupons+1] > total+ custo/2){
                dist[viz][cupons+1] = total + custo/2;
                pq.push({-dist[viz][cupons+1], viz, cupons+1});
            }
        }

    }

}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>n>>m;

    for(int i=0;i<m;i++){
        ll u,v,w;
        cin>>u>>v>>w;
        adj[u].push_back({v,w});
    }

    for(int i=1;i<=n;i++){
        for(int j=0;j<=1;j++){
            dist[i][j] = inf;
        }
    }

    dijkstra(1);

    cout<<min(dist[n][0], dist[n][1]);

    return 0;
}
}
