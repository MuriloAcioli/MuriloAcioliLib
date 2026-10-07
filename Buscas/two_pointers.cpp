#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== TWO POINTERS (JANELA DESLIZANTE) =====================
// ideia central: manter dois ponteiros (l e r) definindo um intervalo contínuo [l, r].
// expande a janela pela direita (r++) acumulando elementos na soma.
// quando a soma ultrapassa o limite S, encolhe a janela pela esquerda (l++) até a soma voltar a ser válida.
//
// REQUISITO: os elementos devem ser NÃO-NEGATIVOS para garantir a propriedade de monotonicidade
// (adicionar um elemento sempre aumenta ou mantém a soma; remover sempre diminui ou mantém).
//
// Complexidade de Tempo: O(N) total (embora exista um 'while' dentro do 'for',
// os ponteiros 'l' e 'r' só andam para a frente no máximo N vezes cada).
// Complexidade de Espaço: O(1) auxiliar.

int main(){
    int n = 7;
    int s = 20;
    vector<int> a = {2, 6, 4, 3, 6, 8, 9};

    // ----- MAIOR SUBARRAY COM SOMA <= S -----
    int l = 0;
    int sum = 0;
    int best = 0; // armazena o tamanho do maior segmento válido encontrado

    for (int r = 0; r < n; r++) {
        sum += a[r];               // inclui o elemento a[r] na janela[cite: 31]

        while (sum > s) {          // se a soma ultrapassar S, reduz a janela pela esquerda[cite: 31]
            sum -= a[l];           // remove o elemento a[l] da soma[cite: 31]
            l++;                   // avança o ponteiro esquerdo[cite: 31]
        }

        // a janela [l, r] atual é válida (soma <= S)
        // calcula o tamanho do segmento contínuo atual (r - l + 1) e atualiza o maior[cite: 31]
        best = max(best, r - l + 1);[cite: 31]
    }

    // Para a = [2, 6, 4, 3, 6, 8, 9] e S = 20:
    // O maior segmento com soma <= 20 é [6, 4, 3, 6] (soma = 19, tamanho = 4)
    // Resultado final: best = 4

    return 0;
}
