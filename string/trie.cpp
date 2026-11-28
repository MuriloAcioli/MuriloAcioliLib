#include <bits/stdc++.h>
using namespace std;

const int MAX_NODES = 1e6 + 5; // Soma total de caracteres de todas as palavras

int trie[MAX_NODES][26];     // trie[u][c] = índice do filho de 'u' pela letra 'c' (0 = não existe)
bool terminal_node[MAX_NODES]; // Marca se alguma palavra termina nesse nó
int qtd_prefixo[MAX_NODES];    // Quantas palavras passam por esse nó
int nodes = 1;                 // Nó 0 é a raiz; o próximo nó criado será o 1

// 1. Inserir palavra - O(|s|)
void insert_trie(const string& s) {
    int curr = 0; // Começa sempre na raiz (0)
    for (char c : s) {
        int idx = c - 'a';
        if (trie[curr][idx] == 0) {
            trie[curr][idx] = nodes++; // Cria um novo nó usando o próximo índice livre
        }
        curr = trie[curr][idx];
        qtd_prefixo[curr]++;
    }
    terminal_node[curr] = true; // Marca como fim de palavra
}

// 2. Buscar palavra exata - O(|s|)
bool search_trie(const string& s) {
    int curr = 0;
    for (char c : s) {
        int idx = c - 'a';
        if (trie[curr][idx] == 0) return false; // Caminho quebrou
        curr = trie[curr][idx];
    }
    return terminal_node[curr]; // Só é true se uma palavra realmente terminar aqui
}

// Retorna quantas palavras inseridas começam com o prefixo 'p' - O(|p|)
int count_prefix(const string& p) {
    int curr = 0;
    for (char c : p) {
        int idx = c - 'a';
        if (trie[curr][idx] == 0) return 0; // Nenhuma palavra tem esse prefixo
        curr = trie[curr][idx];
    }
    return qtd_prefixo[curr]; // Quantidade exata de palavras que passaram por esse nó
}
