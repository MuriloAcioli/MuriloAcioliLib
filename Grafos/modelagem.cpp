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
}
