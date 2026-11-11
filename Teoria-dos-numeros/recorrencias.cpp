// ============================================================================
// EXPONENCIAÇÃO DE MATRIZES PARA RECORRÊNCIAS LINEARES
// ============================================================================
// Quando usar: Para calcular F(N) em recorrências lineares onde N <= 10^18.
// Complexidade Temporal: O(K^3 * log N), onde K é a quantidade de estados.
// Complexidade Espacial: O(K^2)
/*
PASSO A PASSO PARA MONTAR A MATRIZ DE TRANSIÇÃO (T):
---------------------------------------------------
Dada a recorrência: F[n] = c1*F[n-1] + c2*F[n-2] + ... + ck*F[n-k] + C

1. DETERMINAR A DIMENSÃO (K):
   - Sem constante (C = 0): Dimensão K x K
   - Com constante (C != 0): Dimensão (K + 1) x (K + 1)

2. CONSTRUIR A MATRIZ DE TRANSIÇÃO (T):
   - Linha 0 (Coeficientes): Coloque [c1, c2, c3, ..., ck] (e C na última coluna se houver constante).
   - Linhas 1 a K-1 (Deslocamento): Preencha a sub-diagonal com 1 -> T[i][i-1] = 1.
   - Linha K (se houver constante): Coloque [0, 0, ..., 0, 1] para manter o 1 fixo.

3. VETOR DE ESTADO INICIAL (V):
   - Vetor coluna com os primeiros K valores: [F[k], F[k-1], ..., F[1]]^T
   - Se houver constante C, adicione '1' no final da coluna.

4. CÁLCULO FINAL:
   - Para N > K, calcule T^(N - K) via exponenciação rápida.
   - Resposta = (Primeira linha de T^(N - K)) * (Vetor V).
*/

typedef vector<vector<ll>> Matrix;

// Multiplicação de Matrizes: O(N * M * P)
Matrix multiply(const Matrix& A, const Matrix& B, ll mod = MOD) {
    int n = A.size();
    int m = B[0].size();
    int p = A[0].size();
    Matrix C(n, vector<ll>(m, 0));

    for (int i = 0; i < n; i++) {
        for (int k = 0; k < p; k++) {
            if (A[i][k] == 0) continue; // Otimização para matrizes esparsas
            for (int j = 0; j < m; j++) {
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % mod;
            }
        }
    }
    return C;
}

// Exponenciação Rápida de Matriz Quadrada: O(K^3 * log EXP)
Matrix matPow(Matrix A, ll exp, ll mod = MOD) {
    int k = A.size();
    Matrix res(k, vector<ll>(k, 0));
    for (int i = 0; i < k; i++) res[i][i] = 1; // Matriz Identidade

    while (exp > 0) {
        if (exp % 2 == 1) res = multiply(res, A, mod);
        A = multiply(A, A, mod);
        exp /= 2;
    }
    return res;
}

// Exemplo Prático: Quantidade de formas de obter a soma N jogando dados de 6 faces
// DP[n] = 1*DP[n-1] + 1*DP[n-2] + 1*DP[n-3] + 1*DP[n-4] + 1*DP[n-5] + 1*DP[n-6]
ll solveDiceSum(ll n) {
    vector<ll> base = {32, 16, 8, 4, 2, 1}; // DP[6] até DP[1]
    if (n <= 6) return base[6 - n];

    // Matriz de Transição 6x6
    Matrix T = {
        {1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 0},
        {0, 0, 1, 0, 0, 0},
        {0, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 1, 0}
    };

    // Eleva T a (N - 6)
    Matrix T_pow = matPow(T, n - 6);

    // Multiplica a 1ª linha da matriz pelo vetor de casos base
    ll ans = 0;
    for (int j = 0; j < 6; j++) {
        ans = (ans + T_pow[0][j] * base[j]) % MOD;
    }
    return ans;
}
