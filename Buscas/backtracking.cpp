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

//RECEITA DE BOLO

//Identifique: O problema pede para "gerar todos...", "encontrar um caminho...", "verificar se é possível..."?
//As restrições são pequenas (ex: N <= 20)? -> Provavelmente backtracking.
//Defina o Estado: "Quais parâmetros minha função backtrack() precisa?" (Ex: index, soma_atual, linha_atual).
//Defina as Transições: "Quais são minhas escolhas em cada estado?"
//(Ex: "tentar todas as colunas", "incluir ou não incluir o item", "tentar todos os vizinhos no grafo").
//Isso será seu loop for ou suas chamadas recursivas.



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

//----- EXEMPLO ------

// ==================== backtracking.cpp ====================

void backtrack( /* estado atual */ ) {
    // 1. Caso Base: É uma solução completa e válida?
    if (é_solucao_completa(estado_atual)) {
        return armazenar_solucao(estado_atual);
    }

    // 2. Iterar sobre todas as próximas escolhas (Transições)
    for (cada_proxima_escolha) {

        // 3. Poda: A escolha é válida?
        if (é_valida(proxima_escolha)) {

            // 4. FAZER (Aplicar a transição)
            aplica_escolha(proxima_escolha);

            // 5. Recursão (Avançar para o próximo estado)
            backtrack( /* novo estado */ );

            // 6. DESFAZER (O Backtrack real)
            desfaz_escolha(proxima_escolha);
        }
    }

}

//---- SUDOKU -----

// ==================== sudoku.cpp ====================

bool check(const vector<string>& board, int row, int col, char c) {
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == c) return false;
        if (board[i][col] == c) return false;
        if (board[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == c)
            return false;
    }
    return true;
}

bool solveSudoku(vector<string>& board, int i = 0, int j = 0) {
    if (i == 9) return true;
    if (j == 9) return solveSudoku(board, i + 1, 0);

    if (board[i][j] != '.') return solveSudoku(board, i, j + 1);

    for (char c = '1'; c <= '9'; c++) {
        if (check(board, i, j, c)) {
            board[i][j] = c;
            if (solveSudoku(board, i, j + 1)) return true;
            board[i][j] = '.';
        }
    }

    return false;
}


//-------- exemplo path description --------

#include<bits/stdc++.h>
using namespace std;

string s;

const int dx[] = {1,0,0,-1};
const int dy[] = {0,1,-1,0};
const char dd[] = {'D','R','L','U'};

int grid[9][9];

bool valid(int x, int y){

    if(grid[x][y]==0){
        return true;
    }

    return false;
}

int freeNeighbors(int x, int y){

    int c = 0;

    for(int d=0;d<4;d++){
        if(valid(x+dx[d], y+dy[d])){
            c++;
        }
    }

    return c;
}

bool split(int i, int j, int last){

    if(last < 0){
        return false;
    }

    if(valid(i+dx[last], j+dy[last])){
        return false;
    }

    int a, b;

    if(last == 0 || last == 3){
        a = 1;
        b = 2;
    }
    else{
        a = 0;
        b = 3;
    }

    if(valid(i+dx[a], j+dy[a]) && valid(i+dx[b], j+dy[b])){
        return true;
    }

    return false;
}

bool deadEnd(int i, int j){

    int forced = 0;

    for(int d=0;d<4;d++){
        int ax = i + dx[d], ay = j + dy[d];

        if(!valid(ax, ay)){
            continue;
        }

        if(ax==7 && ay==1){
            continue;
        }

        int f = freeNeighbors(ax, ay);

        if(f==0){
            return true;
        }

        if(f==1){
            forced++;
        }
    }

    if(forced>=2){
        return true;
    }

    return false;
}

int resp = 0;

void backtrack(int i, int j, int cont, int last){

    if(i==7 && j==1){
        if(cont==48){
            resp++;
        }
        return;
    }

    if(cont==48){
        return;
    }

    if(split(i,j,last)){
        return;
    }

    if(deadEnd(i,j)){
        return;
    }

    for(int d=0;d<4;d++){
        if(s[cont]!='?' && s[cont]!=dd[d]){
            continue;
        }

        int ax = i + dx[d], ay = j + dy[d];

        if(!valid(ax, ay)){
            continue;
        }

        grid[ax][ay] = 1;
        backtrack(ax,ay,cont+1,d);
        grid[ax][ay] = 0;
    }

}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>s;

    for(int i=0;i<9;i++){
        grid[0][i] = 1;
        grid[8][i] = 1;
        grid[i][0] = 1;
        grid[i][8] = 1;
    }

    grid[1][1] = 1;

    backtrack(1,1,0,-1);

    cout<<resp;

    return 0;
}
