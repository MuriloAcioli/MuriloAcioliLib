//Como gerar? Podemos usar Bitmasks para gerar todos os subconjuntos,
//testando todas as combinações de pegar ou não pegar um item.
//Exemplo: Se i=5 (binário 101), significa "pegar o item 0" e "pegar o item 2".
//Complexidade? O(N×2N), pois precisamos iterar pelos bits para ver quais estão setados.
//usar bitmask:

for (int mask = 0; mask < (1 << n); mask++){
  for(int bit = 0; bit < n; bit++){

    if(mask & (1 << (bit))){
      //bit está no subconjunto
    }
  }
}

//exemplo, usando esse codigo para calcular a soma de
//todos os subconjuntos de {5, 10, 2}

int numeros[] = {5, 10, 2};
int n = 3;

for (int mask = 0; mask < (1 << n); mask++){
  int soma = 0;
  for(int bit = 0; bit < n; bit++){
    if(mask & (1 << (bit))){
      soma+= numeros[bit]
    }
  }
  cout<<soma<<" ";
}

// ============================================================================
// 🧠 BUSCA COMPLETA COM BITMASK (MÁSCARA DE BITS)
// ============================================================================
//
// A Busca Completa (ou Exhaustive Search / Brute Force) é uma técnica onde 
// testamos TODAS as possibilidades de um problema para encontrar a resposta certa.
//
// Quando o problema exige que a gente escolha quais elementos vão fazer parte de 
// um conjunto (ou dividir elementos em dois grupos), a forma mais elegante e rápida 
// de gerar essas combinações no C++ é usando Bitmask (Máscaras de Bits).
//
// ----------------------------------------------------------------------------
// 🚩 Quando usar?
// ----------------------------------------------------------------------------
// A regra de ouro da maratona: Olhe as restrições!
// Se o problema pede para gerar subconjuntos e o número de elementos for pequeno, 
// geralmente N <= 20 ou N <= 25, a luz vermelha da Bitmask deve acender na cabeça.
//
// Isso acontece porque um conjunto de N elementos tem 2^N subconjuntos possíveis. 
// Para N = 20, temos 2^20 (aprox. 1 milhão) de combinações, o que roda em 
// milissegundos no C++.
//
// ----------------------------------------------------------------------------
// ⚙️ Como a magia funciona?
// ----------------------------------------------------------------------------
// A ideia é usar a representação binária de um número inteiro para representar as 
// nossas escolhas.
// Imagine que temos 3 itens (N = 3). Podemos usar um número inteiro de 0 a 7 
// (2^3 - 1) e olhar para os bits dele:
//
// * 0 (Em binário: 000) -> Nenhum item escolhido.
// * 3 (Em binário: 011) -> Escolhemos o Item 0 e o Item 1.
// * 5 (Em binário: 101) -> Escolhemos o Item 0 e o Item 2.
// * 7 (Em binário: 111) -> Todos os itens escolhidos.
//
// O Código Base (Template):
//
 int total_combinacoes = (1 << n); // (1 << n) é a mesma coisa que 2 elevado a N.

 for(int mask = 0; mask < total_combinacoes; mask++) {
     // Agora olhamos para cada um dos N itens
     for(int i = 0; i < n; i++) {
         // O operador '&' verifica se o i-ésimo bit está aceso (1) na 'mask'
if((mask & (1 << i)) != 0) {
//             // O item 'i' faz parte deste subconjunto!
         }
    }
 }
//
// ============================================================================
// 🍏 APLICAÇÃO PRÁTICA: CSES - Apple Division
// ============================================================================
//
// O Problema:
// Você tem N maçãs, cada uma com um peso conhecido. Sua tarefa é dividir essas 
// maçãs em dois grupos de forma que a diferença entre o peso total do Grupo 1 e 
// o peso total do Grupo 2 seja a menor possível.
// Restrições: N <= 20 e os pesos chegam a até 10^9.
//
// A Solução usando Bitmask:
// Podemos testar todas as formas possíveis de colocar as maçãs no Grupo 1 usando 
// a nossa máscara de bits. 
// * Se o bit for 1, a maçã vai para o Grupo 1. 
// * Se for 0, vai para o Grupo 2.
//
// Para otimizar, calculamos a 'soma_total' de todas as maçãs antes. Assim, o 
// peso do Grupo 2 será simplesmente 'soma_total - soma_grupo1'.
//
// A diferença final entre os grupos é |(soma_total - soma_grupo1) - soma_grupo1|
// Ou seja: |soma_total - 2 * soma_grupo1|
//
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

int main() {
    // Otimização de I/O
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> p(n);
    long long soma_total = 0;
    
    // Lê os pesos e já calcula o peso de todas as maçãs juntas
    for (int i = 0; i < n; i++) {
        cin >> p[i];
        soma_total += p[i];
    }

    // Inicializa a menor diferença com um valor infinito.
    // Usamos 2e18 pois a soma máxima (20 * 10^9) não cabe em um int normal!
    long long menor_diferenca = 2e18; 

    // O total de combinações é 2^N
    int total_combinacoes = 1 << n;

    // Testa todas as 2^N formas de montar os grupos
    for (int mask = 0; mask < total_combinacoes; mask++) {
        
        long long soma_grupo1 = 0;

        // Verifica quais maçãs a 'mask' atual colocou no Grupo 1
        for (int i = 0; i < n; i++) {
            // (1 << i) cria um número com apenas o i-ésimo bit aceso.
            // O '&' comercial checa se esse bit também está aceso na 'mask'.
            if ((mask & (1 << i)) != 0) {
                soma_grupo1 += p[i];
            }
        }

        // Se sabemos o Grupo 1, o Grupo 2 é o que sobrou da soma total.
        long long diferenca_atual = abs(soma_total - 2LL * soma_grupo1);

        // Atualiza a resposta se acharmos uma divisão mais justa
        menor_diferenca = min(menor_diferenca, diferenca_atual);
    }

    // Imprime a menor diferença encontrada entre os dois grupos
    cout << menor_diferenca << "\n";

    return 0;
}
