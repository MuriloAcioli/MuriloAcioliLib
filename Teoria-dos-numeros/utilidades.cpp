// fast exp com mod

long long power(long long base, long long exp, long long mod) {
        long long res = 1;
        base %= mod; // Garante que a base inicial e menor que o mod
    
        while (exp > 0) {
            if (exp % 2 == 1) {
                res = (res * base) % mod;
            }
            base = (base * base) % mod;
            exp /= 2;
        }
        return res;
    }

//fast exp normal

ll mod_mul(ll a, ll b, ll mod) {
    return (ll)((__int128)a * b % mod);
}

ll fexp(ll a, ll b){
    ll ret = 1;
    
    ll pot = a; // a^1
    for(ll bit = 0; (1LL<<bit) <= b; bit++){ //itera pelo bit
        if(b & (1LL<<bit)){ //se b tem o bit aceso, multiplica por a^(2^bit)
            ret = mod_mul(ret, pot);
        }
        pot = mod_mul(pot,pot);
    }
    
    return ret;
}
```[cite: 30, 58]

// ambos O(log(exp))

// achar divisores

// Complexidade Temporal: O(sqrt(n))
// Complexidade Espacial: O(qntdivisores(n))

vector<int> getdivisors(int n) {
    vector<int> divisors;

    for (int i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            divisors.push_back(i);

            if (i != n / i) {
                divisors.push_back(n / i);
            }
        }
    }

    return divisors;
}

// contar divisores

// Calcula a soma dos divisores de todos os números no intervalo 1 - LIM.
// Complexidade Temporal: O(N log N)
// Complexidade Espacial: O(N)

long long sumDivisors[LIM];

void sieve() {
    for (int i = 1; i < LIM; i++) {
        for (int j = i; j < LIM; j += i) {
            sumDivisors[j] += i;
        }
    }
}

// Calcula a quantidade de divisores de todos os números no intervalo 1 - LIM.
// Complexidade Temporal: O(N log N)
// Complexidade Espacial: O(N)

long long numDivisors[LIM];

void sieve() {
    for (int i = 1; i < LIM; i++) {
        for (int j = i; j < LIM; j += i) {
            numDivisors[j]++;
        }
    }
}

// crivo otimizado

const int LIM = 1e6 + 5;
bool isPrime[LIM];

// Complexidade Temporal: O(Nlog(log(N)))
// Complexidade Espacial: O(N)

vector<int> sieve() {
    memset(isPrime, 1, sizeof(isPrime));
    isPrime[0] = isPrime[1] = false;

    vector<int> primes;
    for (int i = 2; i < LIM; i++) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (int j = i + i; j < LIM; j += i)
                isPrime[j] = false;
        }
    }

    return primes;
}

// testar se é primo

    bool isPrime(ll n){
        if(n%2==0){
            return false;
        }
        for(ll i=3;i*i <= n;i+=2){
            if(n%i==0){
                return false;
            }
        }
        return true;
    }

// combinatoria com mod

// Complexidade Temporal do pré-processamento: O(MAXN * log(MOD))
// Complexidade Temporal da consulta binomial: O(1)
// Complexidade Espacial: O(MAXN)

typedef long long ll;

ll fact[MAXN], invFact[MAXN];

ll inv(ll n){
    return power(n, MOD-2, MOD);
}

// O(MAXN * log(MOD))
void precompute() {
    fact[0] = invFact[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
        invFact[i] = inv(fact[i]);
    }
}

// O(1)
ll binomial(ll n, ll k) {
    if (k > n || k < 0) return 0;
    return fact[n] * invFact[k] % MOD * invFact[n - k] % MOD;
}


// fatoração

// Complexidade temporal: O(sqrt(n))
// Complexidade espacial: O(qnt_fatores_primos(n))

vector<pair<int, int>> getprimes(int n) {
    vector<pair<int, int>> primes;

    for (int i = 2; i * i <= n; i++) {
        int cnt = 0;

        while (n % i == 0) {
            n /= i;
            cnt++;
        }

        if (cnt > 0) {
            primes.push_back({i, cnt});
        }
    }

    if (n > 1) {
        primes.push_back({n, 1});
    }

    return primes;
}


// testa se N é  A^x . B^y

bool test(ll n, ll a, ll b){

    ll m = n;

    while(true){
        ll r = m;

        while(r % b == 0){
            r /= b;
        }

        if(r == 1){
            return true;
        }

        if(m % a != 0){
            return false;
        }

        m /= a;
    }
}

// testa se N é combinação linear

bool test(ll n, ll a, ll b){

    if(n % __gcd(a, b) == 0){
        return true;
    }

    return false;
}
