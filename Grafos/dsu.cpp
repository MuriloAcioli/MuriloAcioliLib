// =============================================================================
// DISJOINT SET UNION (DSU) / UNION-FIND
// =============================================================================
//
// O QUE É:
// Uma estrutura de dados que rastreia elementos divididos em componentes 
// (conjuntos disjuntos). Ela permite descobrir rapidamente se dois elementos 
// estão no mesmo grupo e unir dois grupos diferentes de forma super eficiente.
//
// OPERAÇÕES PRINCIPAIS:
// 1. find(x): Encontra o "representante" (raiz) do conjunto de 'x'. Usa 
//    Path Compression (Compressão de Caminho) para achatar a árvore e 
//    acelerar buscas futuras.
// 2. unite(x, y): Une os conjuntos de 'x' e 'y'. Usa Union by Size (União 
//    por Tamanho) para colocar a árvore menor sob a raiz da árvore maior, 
//    mantendo o balanceamento.
//
// COMPLEXIDADE:
// - Tempo: O(alpha(N)) amortizado por operação. Na prática, funciona como O(1).
// - Espaço: O(N) para armazenar os vetores de estado.
//
// APLICAÇÕES CLÁSSICAS (Quando usar):
// - Conectividade Dinâmica: Adicionar ligações e perguntar "X chega em Y?" ou 
//   "Quantos grupos isolados existem?".
// - Detecção de Ciclos: Se find(u) == find(v) antes de adicionar a aresta (u, v),
//   adicionar essa aresta formará um ciclo.
// - Algoritmo de Kruskal (MST): Construção de Árvore Geradora Mínima ordenando 
//   arestas pelo peso e unindo sem formar ciclos.
// - Queries Offline de Remoção: Se o problema pede para remover conexões, 
//   leia tudo, monte o grafo final e processe as queries de trás pra frente 
//   (adicionando com DSU no lugar de remover).
// =============================================================================

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005; // Ajuste conforme o limite do problema

int pai[MAXN];
int tamanho[MAXN];

// 1. Inicializa o DSU. NUNCA ESQUEÇA DE CHAMAR NO INÍCIO DO CASO DE TESTE!
void init(int n) {
    for (int i = 0; i <= n; i++) {
        pai[i] = i;      // Cada nó é seu próprio representante inicialmente
        tamanho[i] = 1;  // Tamanho inicial de cada conjunto é 1
    }
}

// 2. Retorna a raiz do conjunto com Compressão de Caminho
int find(int x) {
    if (pai[x] == x) return x;
    return pai[x] = find(pai[x]); // Achata a árvore
}

// 3. Une dois conjuntos utilizando União por Tamanho
void unite(int a, int b) {
    a = find(a);
    b = find(b);

    if (a != b) { // Se já não estão no mesmo conjunto
        if (tamanho[a] < tamanho[b]) {
            swap(a, b); // Garante que 'a' é a maior raiz
        }
        pai[b] = a; // A raiz menor 'b' passa a apontar para a maior 'a'
        tamanho[a] += tamanho[b]; // Atualiza o tamanho do novo conjunto
    }
}
