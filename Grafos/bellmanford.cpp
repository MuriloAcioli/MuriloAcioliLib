/*
 * BELLMAN-FORD
 * 
 * - Objetivo: Encontrar o menor caminho a partir de uma origem em grafos que podem conter pesos negativos.
 * - Ideia Central: Relaxa todas as arestas do grafo N-1 vezes, pois um caminho simples tem no máximo N-1 arestas.
 * - Deteção de Ciclo Negativo: Após N-1 iterações o menor caminho teórico já foi atingido. Se ao rodar mais uma
 *   iteração alguma distância ainda diminuir, significa que existe um ciclo de peso negativo.
 * - Complexidade: O(V * E)
 */

// Inicializar as distâncias
vector<ll> dist(n, INF);                     // Define a distância de todos os nós como infinito
dist[s] = 0;                                 // A distância do nó de origem 's' para ele próprio é 0

// Bellman-Ford
for(int rep = 0; rep < n - 1; rep++)         // Corre N-1 iterações
    for(auto [u, v, w] : edges)              // Percorre todas as arestas do grafo (origem u, destino v, peso w)
        dist[v] = min(dist[v], dist[u] + w); // Relaxamento: tenta melhorar a distância até 'v' passando por 'u'

//Ciclo negativo?
for(auto [u, v, w] : edges)                  // Executa mais uma iteração sobre todas as arestas
    if(dist[v] > dist[u] + w)                // Se a distância ainda for capaz de diminuir
        cicloNegativo = true;                // Confirma-se a presença de um ciclo negativo
