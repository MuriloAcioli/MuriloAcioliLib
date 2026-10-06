#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== PREFIX SUM E VARIAÇÕES =====================
// ideia central: pré-computar em O(N) para responder consultas de
// intervalo em O(1). funciona com qualquer operação que tenha INVERSA
// (soma/subtração, xor/xor, contagem). max, min e gcd NÃO têm inversa.

//----- PREFIX SUM ------
int main(){
    int N = 8;
    vector<int> v = {1, 3, 5, 7, 2, 4, 6, 8};

    //-----prefix sum básico (0-indexado, tamanho N+1)-----
    //psum[i] = soma dos i primeiros elementos = v[0] + ... + v[i-1]
    //psum[0] = 0 (soma de nada) -> evita tratar o caso l = 0 separado
    vector<ll> psum(N + 1, 0);
    for(int i = 0; i < N; i++){          // O(N)
        psum[i + 1] = psum[i] + v[i];
    }
    //soma do intervalo [l, r] (ambos inclusos)
    int l = 2, r = 5;
    ll soma = psum[r + 1] - psum[l];     // 5+7+2+4 = 18   O(1)
    //tipo ll no vetor de somas: evita overflow mesmo com v de int
    //ATENÇÃO: o for precisa de ';' e não ',' -> for(int i = 0; i < N; i++)

//---- SUBARRAY COM SOMA K ----

//Descobrir se existe algum subarray com soma k.
//Soma[l,r] = psum[r] - psum[l-1]
//fixa o r: psum[l-1] = psum[r] - k

set<ll> s;
s.insert(0);
for(int i=0;i<n;i++){
    long long alvo = psum[i] - k;
    if(s.count(alvo)){
        //existe!
    }
    s.insert(psum[i]);
}

//---- DIFFERENCE ARRAY (VETOR DE DIFERENÇAS) ----

// ideia central: aplicar M atualizações de somar +k a um intervalo [l, r] em O(1) cada.
// no final, reconstrói o array resultante fazendo a soma de prefixos em O(N).
// diff[i] guarda a variação de valor da posição i-1 para a posição i.

    // tamanho N+1 para suportar r + 1 = N sem estourar o limite do vetor
    vector<ll> diff(N + 1, 0);

    // Consulta de Atualização: somar k ao intervalo [ql, qr] (ambos inclusos)
    int ql = 1, qr = 4;
    ll val_k = 10;

    diff[ql] += val_k;     // ativa a adição de val_k a partir de ql     O(1)
    diff[qr + 1] -= val_k; // desativa a adição a partir de qr + 1        O(1)

    // Reconstrução do array final após processar TODAS as M atualizações:
    vector<ll> v_final(N, 0);
    ll acum = 0;
    for(int i = 0; i < N; i++){         // O(N)
        acum += diff[i];                // soma de prefixo sobre o vetor diff
        v_final[i] = v[i] + acum;       // valor original + alteração acumulada
    }

    return 0;
}
