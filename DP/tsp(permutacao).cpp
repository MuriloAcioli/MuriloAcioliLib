//ciclo de menor custo


int n, m; // n = número de nós, m = número de arestas
int g[20][20]; // Matriz de adjacência que guarda o custo entre os nós
int dp[20][1<<20]; // Tabela de DP: dp[nó atual][máscara de nós visitados]

int solve(int i, int mask) {
    // Caso base: se a máscara é igual a (2^n - 1), todos os 'n' bits estão ligados (todos nós visitados)
    if(mask == (1<<n)-1){
        return g[i][0]; // Retorna o custo de voltar do último nó para o nó inicial (0)
    }
    
    // Cria uma referência para o estado atual na tabela para facilitar a leitura/escrita
    int& ans = dp[i][mask]; 
    
    // Memoização: se o valor for diferente de -1, este estado já foi calculado antes
    if(ans != -1) return ans; 

    ans = 2e9; // Inicializa a resposta com um valor muito grande (simulando infinito)
    
    // Itera sobre todos os possíveis próximos nós 'j'
    for(int j=0; j<n; j++){
        // Verifica se o j-ésimo bit da máscara está aceso; se sim, o nó já foi visitado
        if (mask & (1<<j)) continue; 
        
        // Pega o custo mínimo entre a resposta atual e a transição para o nó 'j'
        // 'mask ^ (1<<j)' liga o bit do nó 'j' usando a operação XOR
        ans = min(ans, g[i][j] + solve(j, mask ^ (1<<j))); 
    }
    
    return ans; // Retorna o menor custo encontrado para este estado
}



//contar quantos caminhos

// A tabela dp agora guarda "quantidade de caminhos" em vez de "custo mínimo"
long long solve(int i, int mask) {
    // Caso base: todos os nós foram visitados
    if (mask == (1<<n)-1) {
        // Se precisas de fechar o ciclo de volta ao zero e essa aresta existir, retornas 1.
        // (Se existirem arestas inválidas no grafo, deverias verificar se g[i][0] é válido aqui)
        return 1; 
    }
    
    long long& ans = dp[i][mask]; 
    if (ans != -1) return ans; // Memoização

    ans = 0; // Inicializa o contador de caminhos a 0
    
    for (int j = 0; j < n; j++) {
        // Se o nó j já foi visitado, ignora
        if (mask & (1<<j)) continue; 
        
        // Se existirem arestas impossíveis, deves adicionar um 'if (g[i][j] == INVALIDO) continue;'
        
        // Em vez de calcular o mínimo, soma a quantidade de caminhos que vêm do nó 'j'
        ans += solve(j, mask ^ (1<<j)); 
    }
    
    return ans;
}
