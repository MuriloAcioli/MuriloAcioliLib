#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== BINARY SEARCH (BUSCA BINÁRIA) =====================
// ideia central: dividir o espaço de busca pela metade a cada iteração.
// REQUISITO IMPRESCINDÍVEL: o vetor DEVE estar ordenado previamente!
//
// Complexidade de Tempo:
// - 1 Busca Binária: O(log N)
// - Ordenar o vetor + Realizar N buscas: O(N log N) + O(N log N) = O(N log N)
// - Excelente desempenho na prática (viável para N até 5x10^6)
// Complexidade de Espaço: O(1) auxiliar (versão iterativa)

// Função que implementa a busca binária básica para encontrar 'x' no vetor 'a'[cite: 2]
bool binary_search_basico(int n, int x, const vector<int>& a) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        // DICA: 'int mid = left + (right - left) / 2' evita overflow de 'left + right'
        int mid = (left + right) / 2;

        if (a[mid] < x) {
            left = mid + 1;      // o elemento 'x' está na metade direita
        } 
        else if (a[mid] > x) {
            right = mid - 1;     // o elemento 'x' está na metade esquerda
        } 
        else {
            return true;         // elemento encontrado![cite: 2]
        }
    }

    return false;                // elemento não está no vetor[cite: 2]
}

int main(){
    int N = 8;
    vector<int> a = {1, 3, 5, 7, 9, 11, 13, 15}; // vetor já ordenado

    int x = 7;

    if (binary_search_basico(N, x, a)) {
        cout << "Elemento " << x << " encontrado no vetor!" << endl;
    } else {
        cout << "Elemento " << x << " NAO encontrado!" << endl;
    }

    // ----- DICA DE STL (BIBLIOTECA PADRÃO C++) -----
    // O C++ possui a busca binária e buscas de limite já otimizadas:
    //
    // 1. std::binary_search(v.begin(), v.end(), x)
    //    -> Retorna 'true' ou 'false'.
    //
    // 2. std::lower_bound(v.begin(), v.end(), x)
    //    -> Retorna iterador para o PRIMEIRO elemento >= x.
    //
    // 3. std::upper_bound(v.begin(), v.end(), x)
    //    -> Retorna iterador para o PRIMEIRO elemento > x.

    return 0;
}
