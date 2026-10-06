#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== MONOTONIC STACK (PILHA MONOTÔNICA) =====================
// ideia central: manter os elementos na pilha em ordem estritamente crescente.
// elimina elementos "inúteis" (que nunca poderão ser o menor à esquerda de alguém).
// cada elemento é inserido 1 vez e removido NO MÁXIMO 1 vez.
// Complexidade de Tempo: O(N) total (O(1) amortizado por elemento)
// Complexidade de Espaço: O(N) para a pilha e o vetor de resposta

int main(){
    int N = 6;
    vector<int> A = {4, 5, 2, 10, 8, 3};

    //----- PRIMEIRO ELEMENTO MENOR À ESQUERDA (SMALLEST LEFT) -----
    // left[i] guarda o valor do primeiro elemento menor que A[i] à sua esquerda.
    // se não existir elemento menor, recebe -1.
    vector<int> left(N);
    stack<int> st;

    for(int i = 0; i < N; i++){          // O(N) total
        // enquanto o topo for maior ou igual a A[i], ele não pode ser o "menor à esquerda"
        // nem para A[i] nem para os próximos elementos, então é descartado (pop)
        while(!st.empty() && st.top() >= A[i]){
            st.pop();
        }

        // se a pilha não sobrou vazia, o topo é o primeiro elemento menor à esquerda
        if(!st.empty()){
            left[i] = st.top();
        } else {
            left[i] = -1;                // nenhum elemento menor à esquerda
        }

        // insere A[i] na pilha para ser candidato para os elementos das próximas posições
        st.push(A[i]);
    }

    // Resultado esperado para A = [4, 5, 2, 10, 8, 3]:
    // left = [-1, 4, -1, 2, 2, 2]

    return 0;
}
