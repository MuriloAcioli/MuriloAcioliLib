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
