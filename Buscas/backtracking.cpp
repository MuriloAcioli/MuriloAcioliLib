#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== BACKTRACKING (BUSCA INTELIGENTE) =====================
//
// SLIDES 51 e 52: O QUE É BACKTRACKING?
// - É uma técnica de força bruta "inteligente"[cite: 3].
// - ANALOGIA DO LABIRINTO:
//   1. Você avança por um caminho (constrói uma solução parcial)[cite: 3].
//   2. Chega em uma bifurcação (tem várias escolhas)[cite: 3].
//   3. Escolhe um caminho[cite: 3].
//   4. Se bater em um beco sem saída (solução inválida), volta atrás (backtrack)
//      até a última bifurcação e tenta outro caminho[cite: 3].
// - OBJETIVO: Explorar todas as possíveis soluções candidatas, mas descartando (podando)
//   caminhos que já se sabe previamente que não levarão a uma resposta[cite: 3].


// SLIDE 53: COMO PENSAR? (MODELO GENÉRICO DE RECURSÃO)
// Todo backtracking é uma função recursiva baseada em 6 passos fundamentais[cite: 3]:

void modelo_backtrack(/* estado atual */) {
    // 1. CASO BASE: É uma solução completa e válida?
    /*
    if (é_solucao_completa(estado_atual)) {
        armazenar_solucao(estado_atual);
        return;
    }
    */

    // 2. TRANSIÇÕES: Iterar sobre todas as próximas escolhas
    /*
    for (cada_proxima_escolha) {

        // 3. PODA: A escolha é válida?
        if (é_valida(proxima_escolha)) {

            // 4. FAZER: Aplica a transição (modifica o estado)
            aplica_escolha(proxima_escolha);

            // 5. RECURSÃO: Avança para o novo estado
            modelo_backtrack(novo_estado);

            // 6. DESFAZER: O backtrack real (restaura o estado)
            desfaz_escolha(proxima_escolha);
        }
    }
    */
}


// SLIDE 54: ESTADOS
// - PERGUNTA-CHAVE: "O que eu preciso saber agora para tomar a próxima decisão?"[cite: 3]
// - DEFINIÇÃO: Um Estado é uma "foto" da sua solução parcial, contendo as informações
//   mínimas necessárias para continuar a busca[cite: 3].
// - IMPLEMENTAÇÃO: São os parâmetros da sua função recursiva[cite: 3].
// - EXEMPLO NO SUBSET SUM: estado = (int idx, int soma_atual)[cite: 3].


// SLIDE 55: TRANSIÇÕES
// - PERGUNTA-CHAVE: "Quais são minhas próximas escolhas a partir do estado atual?"[cite: 3]
// - DEFINIÇÃO: Uma Transição é a ação ou escolha que leva de um estado para o próximo[cite: 3].
// - IMPLEMENTAÇÃO: É o laço 'for' ou as chamadas de escolha recursivas[cite: 3].
// - EXEMPLO NO SUBSET SUM: Para o elemento v[idx], temos duas escolhas:
//   -> Incluir v[idx] na soma[cite: 3]
//   -> Não incluir v[idx] na soma[cite: 3]


// SLIDE 56: A MÁGICA (FAZER E DESFAZER)
// - FAZER (Aplicar Transição): Modifica a variável ou vetor global/local para registrar a escolha[cite: 3].
// - DESFAZER (Backtrack Real): Restaura o estado exatamente como era antes da escolha[cite: 3].
// - POR QUE DESFAZER? Para que na próxima iteração ou escolha, o estado esteja limpo,
//   como se a tentativa anterior NUNCA tivesse acontecido[cite: 3].


// SLIDE 57: PODA (PRUNING)
// - CONCEITO: Cortar galhos da árvore de busca que nunca levarão a uma solução[cite: 3].
// - É o que torna o backtracking "inteligente" e não uma força bruta cega[cite: 3].
// - EXEMPLO NO SUBSET SUM (com números positivos):
//   Se soma_atual > alvo: é impossível voltar a ter uma soma menor (pois só somamos positivos).
//   Logo, fazemos 'return' imediatamente, economizando tempo exponencial[cite: 3]!


// ===================== EXEMPLO PRÁTICO COMPLETO: SUBSET SUM =====================
// Dado um conjunto de números inteiros positivos e um valor 'alvo',
// encontre todos os subconjuntos cuja soma seja exatamente igual a 'alvo'[cite: 3].

int N_elem = 4;
vector<int> v = {2, 4, 6, 8};
int alvo = 10;

vector<int> subset_atual; // Armazena a solução parcial atual

// Função recursiva representando o estado (idx, soma_atual)[cite: 3]
void subset_sum(int idx, int soma_atual) {

    // [SLIDE 57] PODA (PRUNING): Se a soma já ultrapassou o alvo, para a busca aqui[cite: 3]
    if (soma_atual > alvo) {
        return; // Corte de ramo: economiza visitas desnecessárias[cite: 3]
    }

    // [SLIDE 53] 1. CASO BASE (SUCESSO): Atingiu exatamente o alvo[cite: 3]
    if (soma_atual == alvo) {
        cout << "Subconjunto encontrado: ";
        for (int x : subset_atual) cout << x << " ";
        cout << "\n";
        return;
    }

    // [SLIDE 53] 1. CASO BASE (FALHA): Chegou ao fim do vetor sem atingir o alvo[cite: 3]
    if (idx == N_elem) {
        return;
    }

    // [SLIDE 55] TRANSIÇÕES: Duas escolhas para o elemento v[idx][cite: 3]

    // --- ESCOLHA 1: INCLUIR v[idx] na soma ---
    // [SLIDE 56] 4. FAZER: Aplica a escolha adicionando v[idx] ao estado parcial[cite: 3]
    subset_atual.push_back(v[idx]);

    // [SLIDE 53] 5. RECURSÃO: Avança para (idx + 1) com a soma atualizada[cite: 3]
    subset_sum(idx + 1, soma_atual + v[idx]);

    // [SLIDE 56] 6. DESFAZER: Remove v[idx] para restaurar o estado limpo[cite: 3]
    subset_atual.pop_back();


    // --- ESCOLHA 2: NÃO INCLUIR v[idx] na soma ---
    // [SLIDE 53] 5. RECURSÃO: Apenas avança para o próximo elemento sem alterar a soma[cite: 3]
    subset_sum(idx + 1, soma_atual);
}

int main() {
    cout << "--- Buscando subconjuntos com soma igual a " << alvo << " ---\n";
    
    // Início da busca no estado inicial: índice 0, soma 0[cite: 3]
    subset_sum(0, 0);

    return 0;
}
