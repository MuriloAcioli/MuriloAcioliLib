#include <bits/stdc++.h>
using namespace std;

const int MAX_NODES = 2e5 * 31 + 5; // N números * 30 bits cada

int trie[MAX_NODES][2]; // Só 2 filhos: bit 0 e bit 1
int nodes = 1;          // Nó 0 é a raiz

// 1. Insere os 30 bits de um número na Trie (do bit 29 ao 0)
void insert_bin(int x) {
    int curr = 0;
    for (int i = 29; i >= 0; i--) {
        int bit = (x >> i) & 1; // Pega o i-ésimo bit de x
        if (trie[curr][bit] == 0) {
            trie[curr][bit] = nodes++;
        }
        curr = trie[curr][bit];
        qtd[curr]--;
    }
}

// 2. Remover - O(30) (garanta que 'x' realmente está na Trie antes de remover)
void remove_bin(int x) {
    int curr = 0;
    for (int i = 29; i >= 0; i--) {
        int bit = (x >> i) & 1;
        curr = trie[curr][bit];
        qtd[curr]--; // Apenas decrementa o contador!
    }
}

// 2. Retorna o MAIOR valor de (x ^ y) possível entre todos os 'y' já inseridos
int max_xor(int x) {
    int curr = 0;
    int ans = 0;
    for (int i = 29; i >= 0; i--) {
        int bit = (x >> i) & 1;
        int oposto = 1 - bit; // O bit que queremos encontrar para dar 1 no XOR

        if (trie[curr][oposto] != 0) {
            ans |= (1 << i); // Conseguiu bit 1 nessa posição!
            curr = trie[curr][oposto];
        } else {
            curr = trie[curr][bit]; // Não tinha o oposto, vai pelo igual mesmo
        }
    }
    return ans;
}


// 3. Maior XOR - O(30)
int max_xor(int x) {
    int curr = 0;
    int ans = 0;
    for (int i = 29; i >= 0; i--) {
        int bit = (x >> i) & 1;
        int oposto = 1 - bit;

        // Só pode ir pelo oposto se o filho existir E tiver pelo menos 1 número ativo (qtd > 0)
        int filho_oposto = trie[curr][oposto];
        if (filho_oposto != 0 && qtd[filho_oposto] > 0) {
            ans |= (1 << i);
            curr = filho_oposto;
        } else {
            curr = trie[curr][bit];
        }
    }
    return ans;
}
