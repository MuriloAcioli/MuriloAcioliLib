// resolver static minimum range queries com D&C

struct Query {
    int l, r, idx; // Limites [l, r] da consulta e seu índice original para salvar a resposta
};

void dnc(int l, int r, vector<Query> queries) {
    // Caso base: intervalo inválido ou nenhuma consulta restante neste ramo
    if (l > r || queries.empty()) return;

    int m = (l + r) / 2; // Ponto médio que divide o intervalo atual ao meio
    vector<Query> left, right, cur; // Grupos: à esquerda de m, à direita de m, ou cruzando m

    for (Query qr : queries) {
        if (qr.l <= m && m <= qr.r) cur.push_back(qr); // A consulta passa por m: será resolvida agora
        else if (qr.r < m) left.push_back(qr);          // Totalmente à esquerda de m: desce para [l, m - 1]
        else right.push_back(qr);                       // Totalmente à direita de m: desce para [m + 1, r]
    }

    // Resolve recursivamente as consultas que não tocam o meio m
    dnc(l, m - 1, left);
    dnc(m + 1, r, right);

    // Declara os vetores vazios e insere o ponto de partida a[m] na posição 0 (distância 0 de m)
    vector<int> suf;
    vector<int> pref;
    suf.push_back(a[m]);
    pref.push_back(a[m]);

    // Pré-calcula os mínimos acumulados partindo de m para os dois lados
    for (int i = m - 1; i >= l; i--) suf.push_back(min(a[i], suf.back()));  // Guarda min(a[i..m]) no índice (m - i)
    for (int i = m + 1; i <= r; i++) pref.push_back(min(a[i], pref.back())); // Guarda min(a[m..i]) no índice (i - m)

    // Responde em O(1) cada consulta que cruza m combinando o lado esquerdo e o direito
    for (Query qr : cur) {
        ans[qr.idx] = min(suf[m - qr.l], pref[qr.r - m]); // min(mínimo de [qr.l..m], mínimo de [m..qr.r])
    }
}


// na main:
//-----------
//-----------


#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Query{
    ll l,r,idx;
};

vector<ll> a;
vector<ll> ans;

void dnc(ll l, ll r, vector<Query> queries){
    if(l>r || queries.empty()){
        return;
    }

    ll m = (l+r)/2;
    vector<Query> left, right, cur;

    for(Query qr : queries){
        if(qr.l <= m && m <= qr.r){
            cur.push_back(qr);
        }
        else if(qr.r < m){
            left.push_back(qr);
        }
        else{
            right.push_back(qr);
        }
    }

    dnc(l, m-1, left);
    dnc(m+1, r, right);

    vector<ll> suf;
    vector<ll> pref;
    suf.push_back(a[m]);
    pref.push_back(a[m]);

    for(ll i=m-1;i>=l;i--){
        suf.push_back(min(a[i], suf.back()));
    }
    for(ll i=m+1;i<=r;i++){
        pref.push_back(min(a[i], pref.back()));
    }

    for(Query qr : cur){
        ans[qr.idx] = min(suf[m-qr.l], pref[qr.r-m]);
    }

}

int main(){

    ios::sync_with_stdio(false);
    cin.tie(0);

    ll n,q;
    cin>>n>>q;

    a.resize(n+1);
    ans.resize(q+1);

    for(ll i=0;i<n;i++){
        ll x;
        cin>>x;
        a[i] = x;
    }

    vector<Query> queries;

    for(ll i=0;i<q;i++){
        ll a,b;
        cin>>a>>b;
        a--;
        b--;
        queries.push_back({a,b,i});
    }

    dnc(0, n-1, queries);

    for(ll i=0;i<q;i++){
        cout<<ans[i]<<"\n";
    }

    return 0;
}

// ----------------
// contar inversões
// ----------------

vector<int> a;            // Array de entrada
long long inversions = 0; // Usa long long porque o máximo de inversões é n*(n-1)/2 (pode estourar int)

// Junta dois vetores já ordenados ('left' e 'right') em um único vetor ordenado 'c' em O(n)
vector<int> merge(const vector<int>& left, const vector<int>& right) {
    vector<int> c;
    int l = 0, r = 0; // Ponteiros para percorrer 'left' e 'right'

    // Compara os menores elementos restantes de cada metade e insere o menor em 'c'
    while (l < (int)left.size() && r < (int)right.size()) {
        if (left[l] <= right[r]) {
            c.push_back(left[l]);
            l++;
        } else {
            c.push_back(right[r]);
            r++;
        }
    }

    // Copia o que sobrou de 'left' (caso 'right' tenha acabado primeiro)
    while (l < (int)left.size()) {
        c.push_back(left[l]);
        l++;
    }

    // Copia o que sobrou de 'right' (caso 'left' tenha acabado primeiro)
    while (r < (int)right.size()) {
        c.push_back(right[r]);
        r++;
    }

    return c;
}

// Ordena o intervalo a[l..r] e acumula as inversões encontradas
void merge_sort(int l, int r) {
    if (l >= r) return; // Caso base: intervalo vazio ou com 1 único elemento (0 inversões)

    int m = (l + r) / 2;     // Ponto médio do intervalo
    merge_sort(l, m);        // Ordena e conta inversões na metade esquerda [l..m]
    merge_sort(m + 1, r);    // Ordena e conta inversões na metade direita [m+1..r]

    // Copia as duas metades já ordenadas para vetores auxiliares
    vector<int> left(a.begin() + l, a.begin() + m + 1);
    vector<int> right(a.begin() + m + 1, a.begin() + r + 1);

    // Conta quantos elementos de 'right' são menores que cada elemento 'x' de 'left'
    int R = 0; // Ponteiro que avança apenas para frente em 'right' (Two Pointers)
    for (int x : left) {
        while (R < (int)right.size() && right[R] < x) {
            R++; // Avança enquanto o elemento da direita for menor que 'x'
        }
        inversions += R; // Todos os 'R' primeiros elementos de 'right' formam inversão com 'x'
    }

    // Intercala as duas metades ordenadas e atualiza o array original 'a'
    vector<int> c = merge(left, right);
    for (int i = l; i <= r; i++) {
        a[i] = c[i - l];
    }
}
