/*
 * ============================================================================
 * DETALHES DA ESTRUTURA DA SEGMENT TREE (0-INDEXADA)
 * ============================================================================
 *
 * 1. Mapeamento da Árvore em um Array Linear (Raiz no índice 0):
 *    Em vez de usar ponteiros, guardamos a árvore binária nível por nível
 *    dentro de um único vetor. Para qualquer nó no índice 'x':
 *      - Filho da esquerda : Left(x)   = 2 * x + 1
 *      - Filho da direita  : Right(x)  = 2 * x + 2
 *      - Nó pai            : Parent(x) = (x - 1) / 2  (divisão inteira)
 *
 *    Exemplo dos índices no vetor:
 *            0          -> raiz
 *          /   \
 *         1     2       -> filhos de 0: (2*0 + 1 = 1) e (2*0 + 2 = 2)
 *        / \   / \
 *       3   4 5   6     -> filhos de 1: 3 e 4 | filhos de 2: 5 e 6
 *
 * 2. Por que declarar o array 'seg' com tamanho 4 * N?
 *    - Se N for potência de 2 (ex: N = 8), uma árvore binária completa com
 *      N folhas possui exatamente (2 * N - 1) nós (no exemplo, 15 nós).
 *    - Quando N NÃO é potência de 2 (ex: N = 6), o último nível da árvore
 *      fica incompleto e as fórmulas (2*x + 1) e (2*x + 2) acabam pulando
 *      alguns índices, deixando "buracos" não utilizados no vetor.
 *    - Como a próxima potência de 2 logo acima de N é no máximo 2 * N, o
 *      maior índice acessado será sempre menor que 2 * (2 * N) = 4 * N.
 *      Por segurança, aloca-se 4 * N para evitar estouro de memória (SegFault).
 */
//ll seg[4 * MAXN];
 
 
/*
 * ============================================================================
 * O QUE É A FUNÇÃO 'join' E O ELEMENTO NEUTRO?
 * ============================================================================
 *
 * 1. Função join(a, b):
 *    Define COMO combinar as respostas dos dois filhos (esquerdo e direito)
 *    para formar a resposta do nó pai. Basta alterar essa função para adaptar
 *    a Segment Tree a diferentes problemas (a operação precisa ser associativa).
 *
 * 2. Elemento Neutro (retornado na 'query' quando o intervalo está fora de [L, R]):
 *    É o valor que NÃO interfere na resposta quando combinado no join().
 *
 *    Exemplos mais usados:
 *    - Soma:   join(a, b) = a + b       | Neutro = 0
 *    - Mínimo: join(a, b) = min(a, b)   | Neutro = INF  (ex: 1e18)
 *    - Máximo: join(a, b) = max(a, b)   | Neutro = -INF (ex: -1e18)
 *    - MDC:    join(a, b) = gcd(a, b)   | Neutro = 0
 *    - XOR:    join(a, b) = a ^ b       | Neutro = 0
 */
 
/*
 * ============================================================================
 * COMPLEXIDADES (n = tamanho do array, q = número de operações)
 * ============================================================================
 *
 *    join(a, b) : O(1)        (para soma/min/max/gcd/xor; se o nó for uma
 *                              struct, é O(1) enquanto a combinação for O(1))
 *    build()    : O(n)        (2n - 1 nós, cada um visitado uma vez, join O(1))
 *    query(L,R) : O(log n)    (em cada nível visita no máximo ~4 nós; só desce
 *                              nos nós parcialmente cobertos)
 *    update(i,v): O(log n)    (desce por um único caminho raiz -> folha e
 *                              recalcula os pais na volta)
 *
 *    Memória    : O(n)        (vetor com 4 * n posições)
 *    Total      : O(n + q log n)
 *
 *    Se a operação do join custar O(k) em vez de O(1), multiplique: build vira
 *    O(n * k) e query/update viram O(k log n).
 */
const ll NEUTRAL = 0; // Alterar conforme o problema (ex: INF para mínimo)
// Complexidade: O(1)
ll join(ll a, ll b) {
    return a + b;     // Alterar conforme o problema (ex: min(a, b))
}
 
 
// -------------------------------------------
// segment-tree para dynamic range min queries
// -------------------------------------------
 
// Complexidade: O(n) -> visita cada um dos ~2n nós uma única vez, com join O(1)
// [l, r]: intervalo do array que o nó atual 'idx' representa (começa na raiz idx = 0 cobrindo [0, n - 1])
void build(int l = 0, int r = n - 1, int idx = 0) {
    if (l == r) {
        seg[idx] = a[l]; // Caso base (folha): o intervalo tem tamanho 1, então guarda o próprio valor do array
        return;
    }
    int mid = (l + r) / 2;                               // Divide o intervalo atual ao meio
    build(l, mid, 2 * idx + 1);                          // Constrói recursivamente o filho da esquerda [l, mid]
    build(mid + 1, r, 2 * idx + 2);                      // Constrói recursivamente o filho da direita [mid + 1, r]
    seg[idx] = join(seg[2 * idx + 1], seg[2 * idx + 2]); // Combina as respostas dos dois filhos para preencher o nó pai
}
 
// Complexidade: O(log n) -> a altura da árvore é log n e, por nível, no máximo ~4 nós são visitados
// [L, R]: intervalo pedido na consulta | [l, r]: intervalo coberto pelo nó atual 'idx'
ll query(int L, int R, int l = 0, int r = n - 1, int idx = 0) {
    if (R < l || L > r) return 0;          // Totalmente fora de [L, R]: retorna o elemento neutro (ex: 0 p/ soma, INF p/ min)
    if (L <= l && r <= R) return seg[idx]; // Totalmente dentro de [L, R]: aproveita o valor já salvo no nó sem descer mais
    int mid = (l + r) / 2;                 // Parcialmente dentro: divide ao meio para consultar os dois filhos
    return join(
        query(L, R, l, mid, 2 * idx + 1),      // Busca a parte relevante no filho da esquerda
        query(L, R, mid + 1, r, 2 * idx + 2)   // Busca a parte relevante no filho da direita
    );
}
 
// Complexidade: O(log n) -> desce por um único caminho raiz -> folha (uma chamada recursiva por nível)
// i: índice do array a ser alterado | val: novo valor | [l, r]: intervalo do nó atual 'idx'
void update(int i, ll val, int l = 0, int r = n - 1, int idx = 0) {
    if (l == r) {
        seg[idx] = val; // Chegou na folha correspondente à posição 'i': atualiza o valor
        return;
    }
    int mid = (l + r) / 2;                               // Divide o intervalo ao meio para decidir para qual lado descer
    if (i <= mid) update(i, val, l, mid, 2 * idx + 1);   // Se 'i' está na metade esquerda, atualiza apenas o filho esquerdo
    else update(i, val, mid + 1, r, 2 * idx + 2);        // Caso contrário, atualiza apenas o filho direito
    seg[idx] = join(seg[2 * idx + 1], seg[2 * idx + 2]); // Na volta da recursão, recalcula o nó pai usando o filho alterado
}


// uso na main

#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

ll join(ll a, ll b){
    return min(a,b);
}

ll n;
const ll maxn = 2e5 + 5;
ll a[maxn];
ll seg[4*maxn];
ll inf = 1e18;

void build(ll l=0, ll r=n-1, ll idx=0){
    if(l==r){
        seg[idx] = a[l];
        return;
    }
    ll mid = (l+r)/2;
    build(l, mid, 2*idx +1);
    build(mid+1, r, 2*idx + 2);
    seg[idx] = join(seg[2*idx +1], seg[2*idx + 2]);
}

ll query(ll L, ll R, ll l=0, ll r=n-1, ll idx=0){
    if(R<l || L>r){
        return inf;
    }
    if(L<=l && r<=R){
        return seg[idx];
    }
    ll mid = (l+r)/2;
    return join(query(L,R,l,mid,2*idx +1), query(L,R,mid+1,r,2*idx +2));
}

void update(ll i, ll val, ll l=0, ll r=n-1, ll idx=0){
    if(l==r){
        seg[idx] = val;
        return;
    }
    ll mid = (l+r)/2;
    if(i<=mid){
        update(i, val, l, mid, 2*idx +1);
    }
    else{
        update(i,val,mid+1,r,2*idx +2);
    }
    seg[idx] = join(seg[2*idx +1], seg[2*idx +2]);
}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    ll q;
    cin>>n>>q;

    for(ll i=0;i<n;i++){
        ll x;
        cin>>x;
        a[i] = x;
    }

    build();

    while(q--){
        ll t;
        cin>>t;
        if(t==1){
            ll k,u;
            cin>>k>>u;
            update(k-1, u);
        }
        else{
            ll a,b;
            cin>>a>>b;
            ll resp = query(a-1, b-1);
            cout<<resp<<"\n";
        }
    }

    return 0;
}


// encontrar no de psum o primeiro indice com soma >= k

ll query(ll k, ll l=0, ll r=n-1, ll idx=0){
    if(l==r){
        return l;
    }
    ll mid = (l+r)/2;
    ll esq = 2*idx + 1;
    ll dir = 2*idx + 2;
    if(seg[esq] >= k){
        return query(k, l, mid, esq);
    }
    return query(k-seg[esq], mid+1, r, dir);
}
