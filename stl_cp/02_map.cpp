#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== MAP =====================
// map: chave -> valor, ORDENADO pela chave (árvore balanceada)
//   operações O(log N)
// unordered_map: tabela hash, O(1) médio mas O(N) no pior caso
//   NÃO ordenado
// multimap: aceita chaves repetidas (raro)

int main(){
    map<string, int> m;

    //-----inserir / acessar-----
    m["abc"] = 5;            // cria se não existir
    m["abc"]++;              // 6
    m.insert({"xyz", 1});    // não sobrescreve se já existir
    m.emplace("k", 3);
    // CUIDADO: m[k] em chave inexistente CRIA a chave com valor 0.
    // só de ler m["nao_existe"] ela passa a existir!

    //-----verificar existência-----
    bool tem = m.count("abc");          // 0 ou 1  O(log N)
    auto it = m.find("abc");            // m.end() se não achar
    if(it != m.end()){
        cout << it->first << " " << it->second << "\n";
    }
    int val = m.at("abc");              // lança exceção se não existir

    //-----remover-----
    m.erase("abc");                     // por chave
    m.erase(m.find("xyz"));             // por iterador (find tem que achar!)

    //-----percorrer (em ordem crescente de chave)-----
    for(auto &p : m) cout << p.first << " " << p.second << "\n";
    for(auto &[chave, valor] : m) cout << chave << valor << "\n"; // C++17

    //-----menor e maior chave-----
    if(!m.empty()){
        auto menor = m.begin();         // menor chave
        auto maior = m.rbegin();        // maior chave
        cout << menor->first << " " << maior->first << "\n";
    }

    //-----lower_bound / upper_bound (funções MEMBRO)-----
    map<int,int> mi = {{1,10},{3,30},{5,50}};
    auto l = mi.lower_bound(3);         // primeira chave >= 3  -> {3,30}
    auto u = mi.upper_bound(3);         // primeira chave > 3   -> {5,50}
    // se não existir devolve mi.end()
    // para achar o MAIOR <= x: u = upper_bound(x); if(u != begin) u--;

    //-----tamanho-----
    int sz = m.size();
    m.clear();

    //-----frequência (uso mais comum)-----
    vector<int> v = {1,2,2,3,3,3};
    map<int,int> freq;
    for(int x : v) freq[x]++;           // freq = {1:1, 2:2, 3:3}

    //-----map com chave pair / vector-----
    map<pair<int,int>, int> grid;
    grid[{2,3}] = 7;
    // pair e vector funcionam em map (têm operator <)
    // em unordered_map NÃO funcionam direto (precisa de hash próprio)

    //-----unordered_map-----
    unordered_map<int,int> um;
    um[5] = 1;
    um.reserve(1 << 20);                // reduz colisões/rehash
    // mais rápido, mas sem ordem (não tem lower_bound, begin não é o menor)
    // risco: em Codeforces fazem testes anti-hash -> TLE (hack)
    // hash customizado seguro (splitmix64):
    struct chash {
        static uint64_t splitmix64(uint64_t x){
            x += 0x9e3779b97f4a7c15;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
            x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
            return x ^ (x >> 31);
        }
        size_t operator()(uint64_t x) const {
            static const uint64_t R = chrono::steady_clock::now().time_since_epoch().count();
            return splitmix64(x + R);
        }
    };
    unordered_map<ll,int,chash> seguro;
    seguro[123456789LL] = 1;

    //-----multimap-----
    multimap<int,int> mm;
    mm.insert({1, 10});
    mm.insert({1, 20});                 // chave repetida OK
    // mm[1] NÃO existe (sem operator[])
    // mm.count(1) = 2; mm.equal_range(1) devolve a faixa
    return 0;
}
