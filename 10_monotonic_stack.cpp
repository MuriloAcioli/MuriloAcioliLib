#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== MONOTONIC STACK (PILHA MONOTÔNICA) =====================
// pilha que se mantém sempre ordenada (crescente ou decrescente).
// antes de empilhar o elemento atual, desempilha quem "quebra" a ordem.
// cada elemento entra 1 vez e sai 1 vez -> O(N) total (e não O(N^2))
//
// resolve, para cada i, em O(N) no total:
//   - primeiro elemento MAIOR  à direita / à esquerda
//   - primeiro elemento MENOR  à direita / à esquerda
//
// regras de ouro:
//   1) guardar ÍNDICES na pilha (dá pra pegar v[idx] e a posição)
//   2) quem é desempilhado em i acabou de achar sua resposta (se for p/ direita)
//   3) quem sobra na pilha após desempilhar é a resposta de i (se for p/ esquerda)
//   4) quem nunca é desempilhado não tem resposta -> n (direita) ou -1 (esquerda)

// -------- 1) PRÓXIMO MAIOR À DIREITA (next greater element) --------
// res[i] = menor j > i com v[j] > v[i]   (n se não existir)
// pilha fica DECRESCENTE (do fundo pro topo)
vector<int> next_greater(const vector<int> &v){
    int n = v.size();
    vector<int> res(n, n);
    stack<int> st;
    for(int i = 0; i < n; i++){
        while(!st.empty() && v[st.top()] < v[i]){   // v[i] é maior que o topo
            res[st.top()] = i;                       // topo achou o seu próximo maior
            st.pop();
        }
        st.push(i);
    }
    return res;
}

// -------- 2) PRÓXIMO MENOR À DIREITA (next smaller element) --------
// res[i] = menor j > i com v[j] < v[i]   (n se não existir)
// pilha fica CRESCENTE
vector<int> next_smaller(const vector<int> &v){
    int n = v.size();
    vector<int> res(n, n);
    stack<int> st;
    for(int i = 0; i < n; i++){
        while(!st.empty() && v[st.top()] > v[i]){   // v[i] é menor que o topo
            res[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    return res;
}

// -------- 3) MAIOR ANTERIOR À ESQUERDA (previous greater element) --------
// res[i] = maior j < i com v[j] > v[i]   (-1 se não existir)
// aqui a resposta de i é o que SOBRA no topo depois de limpar
vector<int> prev_greater(const vector<int> &v){
    int n = v.size();
    vector<int> res(n, -1);
    stack<int> st;
    for(int i = 0; i < n; i++){
        while(!st.empty() && v[st.top()] <= v[i]) st.pop();  // não servem mais
        if(!st.empty()) res[i] = st.top();
        st.push(i);
    }
    return res;
}

// -------- 4) MENOR ANTERIOR À ESQUERDA (previous smaller element) --------
// res[i] = maior j < i com v[j] < v[i]   (-1 se não existir)
vector<int> prev_smaller(const vector<int> &v){
    int n = v.size();
    vector<int> res(n, -1);
    stack<int> st;
    for(int i = 0; i < n; i++){
        while(!st.empty() && v[st.top()] >= v[i]) st.pop();
        if(!st.empty()) res[i] = st.top();
        st.push(i);
    }
    return res;
}

// -------- versão da direita varrendo da DIREITA PARA A ESQUERDA --------
// equivalente ao next_greater, mas no estilo "resposta é o topo"
vector<int> next_greater_v2(const vector<int> &v){
    int n = v.size();
    vector<int> res(n, n);
    stack<int> st;
    for(int i = n - 1; i >= 0; i--){
        while(!st.empty() && v[st.top()] <= v[i]) st.pop();
        if(!st.empty()) res[i] = st.top();
        st.push(i);
    }
    return res;
}
// regra: varrer na MESMA direção da resposta -> resposta é quem sai (ou o topo)
//        varrer na direção OPOSTA -> resposta é o que sobra no topo
// para next smaller v2: trocar <= por >=

// ===== TABELA RESUMO (strict = estritamente) =====
//  o que procuro        | varre   | desempilha enquanto | resposta
//  próx. MAIOR  (dir)   | 0..n-1  | v[top] <  v[i]      | quem sai recebe i
//  próx. MENOR  (dir)   | 0..n-1  | v[top] >  v[i]      | quem sai recebe i
//  ant.  MAIOR  (esq)   | 0..n-1  | v[top] <= v[i]      | topo restante
//  ant.  MENOR  (esq)   | 0..n-1  | v[top] >= v[i]      | topo restante
// (com < e > na pilha, os iguais NÃO contam como maior/menor: é "estrito".
//  para "maior ou igual" troque a comparação por <= ou >=)

// ===== APLICAÇÃO 1: elemento de coordenadas circulares =====
// array circular: o próximo maior pode estar "dando a volta"
// percorre 2n posições, usando i % n; só empilha na primeira volta
vector<int> next_greater_circular(const vector<int> &v){
    int n = v.size();
    vector<int> res(n, -1);            // aqui devolve o ÍNDICE ou -1
    stack<int> st;
    for(int i = 0; i < 2 * n; i++){
        int idx = i % n;
        while(!st.empty() && v[st.top()] < v[idx]){
            res[st.top()] = idx;
            st.pop();
        }
        if(i < n) st.push(idx);
    }
    return res;
}

// ===== APLICAÇÃO 2: maior retângulo em histograma =====
// para cada barra i como a MENOR do retângulo, a largura vai até
// o menor anterior (L) e o próximo menor (R):  largura = R - L - 1
ll maior_retangulo(const vector<int> &h){
    int n = h.size();
    vector<int> L(n, -1), R(n, n);
    stack<int> st;
    for(int i = 0; i < n; i++){
        while(!st.empty() && h[st.top()] >= h[i]){
            R[st.top()] = i;           // próximo menor (ou igual)
            st.pop();
        }
        if(!st.empty()) L[i] = st.top();   // anterior estritamente menor
        st.push(i);
    }
    ll best = 0;
    for(int i = 0; i < n; i++) best = max(best, (ll)h[i] * (R[i] - L[i] - 1));
    return best;
}
// uma única passada calcula L e R juntos
// matriz binária: maior retângulo de 1s = aplicar isso linha a linha

// ===== APLICAÇÃO 3: soma dos mínimos de todos os subarrays =====
// contribuição: v[i] é o mínimo em (i - L[i]) * (R[i] - i) subarrays
// EMPATES: se há valores iguais, o mesmo subarray seria contado várias vezes.
// solução: de um lado usar estrito (<), do outro não estrito (<=)
//   L[i] = anterior estritamente MENOR
//   R[i] = próximo MENOR OU IGUAL
ll soma_minimos_subarrays(const vector<int> &v){
    int n = v.size();
    vector<int> L(n, -1), R(n, n);
    stack<int> st;
    for(int i = 0; i < n; i++){
        while(!st.empty() && v[st.top()] >= v[i]){
            R[st.top()] = i;           // próximo menor ou igual
            st.pop();
        }
        if(!st.empty()) L[i] = st.top();   // anterior estritamente menor
        st.push(i);
    }
    ll soma = 0;
    for(int i = 0; i < n; i++) soma += (ll)v[i] * (i - L[i]) * (R[i] - i);
    return soma;
}
// soma dos MÁXIMOS: mesma ideia trocando < por >
// soma de (max - min) de todos os subarrays = soma_max - soma_min
// cuidado com overflow: usar ll, e mod se o enunciado pedir

// ===== APLICAÇÃO 4: stock span =====
// span[i] = quantos dias seguidos (incluindo hoje) o preço foi <= preço de hoje
// = i - (índice do anterior estritamente MAIOR)
vector<int> stock_span(const vector<int> &p){
    vector<int> pg = prev_greater(p), span(p.size());
    for(int i = 0; i < (int)p.size(); i++) span[i] = i - pg[i];
    return span;
}

// ===== APLICAÇÃO 5: remover k dígitos para obter o menor número =====
// pilha crescente de dígitos: enquanto o topo for maior que o atual
// e ainda puder remover, remove
string remove_k_digitos(string num, int k){
    string st;                         // string funciona como pilha
    for(char c : num){
        while(k > 0 && !st.empty() && st.back() > c){ st.pop_back(); k--; }
        st.push_back(c);
    }
    while(k > 0 && !st.empty()){ st.pop_back(); k--; }
    return st;                         // (tirar zeros à esquerda se precisar)
}
// usar vector/string como pilha (push_back/back/pop_back) é mais rápido
// que std::stack e permite olhar o conteúdo

// ===== OBSERVAÇÕES =====
// - se quiser o VALOR em vez do índice: v[res[i]] (cuidado com n e -1)
// - se precisar da distância: res[i] - i  (direita) ou i - res[i] (esquerda)
// - ordem de empilhar/desempilhar: sempre "limpa -> responde -> empilha"
// - pilha monotônica x deque monotônico: a pilha resolve "primeiro maior/menor",
//   o deque (sliding window) resolve "máximo/mínimo numa janela de tamanho k"
// - problemas típicos: histograma, soma dos mínimos, trapping rain water,
//   visibilidade de prédios, dias até temperatura maior, "ver" pessoas na fila

// ===== testes (compara com força bruta) =====
int main(){
    mt19937 rng(7);
    for(int it = 0; it < 2000; it++){
        int n = rng() % 12 + 1;
        vector<int> v(n);
        for(int &x : v) x = rng() % 6;       // valores pequenos: muitos empates

        vector<int> ng = next_greater(v), ns = next_smaller(v);
        vector<int> pg = prev_greater(v), ps = prev_smaller(v);
        vector<int> ng2 = next_greater_v2(v);
        vector<int> circ = next_greater_circular(v);
        for(int i = 0; i < n; i++){
            int a = n, b = n, c = -1, d = -1, e = -1;
            for(int j = i + 1; j < n; j++){ if(v[j] > v[i]){ a = j; break; } }
            for(int j = i + 1; j < n; j++){ if(v[j] < v[i]){ b = j; break; } }
            for(int j = i - 1; j >= 0; j--){ if(v[j] > v[i]){ c = j; break; } }
            for(int j = i - 1; j >= 0; j--){ if(v[j] < v[i]){ d = j; break; } }
            for(int k = 1; k < n; k++){ if(v[(i + k) % n] > v[i]){ e = (i + k) % n; break; } }
            assert(ng[i] == a && ns[i] == b && pg[i] == c && ps[i] == d);
            assert(ng2[i] == a && circ[i] == e);
        }
        ll sm = 0, hist = 0;
        for(int l = 0; l < n; l++){
            int mn = INT_MAX;
            for(int r = l; r < n; r++){
                mn = min(mn, v[r]);
                sm += mn;
                hist = max(hist, (ll)mn * (r - l + 1));
            }
        }
        assert(soma_minimos_subarrays(v) == sm);
        assert(maior_retangulo(v) == hist);
    }
    vector<int> ex = {2, 1, 5, 3, 6};
    for(int x : next_greater(ex)) cout << x << " ";   // 2 2 4 4 5
    cout << "\n" << remove_k_digitos("1432219", 3) << "\n";  // 1219
    cout << "todos os testes passaram\n";
    return 0;
}
