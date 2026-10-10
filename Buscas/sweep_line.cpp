//dados N intervalos abertos e Q queries, para cada querie em quantos intervalos ela se encontra
//exemplo
//N = 3
// (1,5) (3,7) (4,10)
//Q = 3
//6, 2, 4
//resp: 2, 1, 3

//como resolver sem ser bruteforce?

//1° armazenar os intervalos usando um vetor de pair

//2° criamos um vetor onde somamos 1 em cada posição onde um intervalo foi iniciado,
// e subtraímos 1 em cada posição onde um intervalo foi encerrado. 

//3° faz prefix sum com esse vetor

//resolvendo o exemplo:

//vetor: 1, 0, 1, 1, -1, 0, -1, 0, 0, -1
//psum: 0, 1, 1, 2, 3, 2, 2, 1, 1, 1, 0
//observe que o prefix sum tem as respostas para os numeros de 0 a 10

//Código:
//vamos usar 2 vetores de tamanho do maior número possível de um ponto do intervalo

vector<int> contador(MAXN+1,0);
vector<int> prefixsum(MAXN+1,0);

for(auto [l, r]: v){
    contador[l]++;
    contador[r]--;
}

for (int i=1; i<=MAXN; i++) {
    prefixsum[i] = contador[i] + prefixsum[i-1];
}

while(q--) {
    int x;
    cin >> x;
    cout << prefixsum[x] << "\n";
}

//num vetor só cabem 10^6 numeros, e se MAXN = 10^9?
//comprimir coordenadas
//sortar e depois aplicar erase unique para tirar as duplicatas
//altera o vetor de contagem usando o lower bound
//acessa as queries usando o upper bound - 1

for(auto: [l, r]: events) {
    int pos1 = lower_bound(v.begin(), v.end(), l) - v.begin();
    int pos2 = lower_bound(v.begin(), v.end(), r) - v.begin();
    contador[pos1]++, contador[pos2]--;
}

for (int i=1; i<=sz; i++) {
    prefixsum[i] = contador[i] + prefixsum[i-1];
}

while(q--) {
    ll pos;
    cin >> pos;
    cout << prefixsum[(upper_bound(v.begin(), v.end(), pos) - v.begin())-1] << "\n";
}

// o valor psum[i] representa o intervalo [v[i], v[i+1] - 1] !!

//exemplo de codigo meu usando isso:

int n;
    cin>>n;

    vector<pair<long long, long long> > events;
    vector<long long> v;

    for(int i=0;i<n;i++){
        long long a,b;
        cin>>a>>b;
        events.push_back(make_pair(a,b));
        v.push_back(a);
        v.push_back(b);
    }

    //ficar atento pq as vezes o intervalo tem q decrementear em r+1
//Use r+1 para itens discretos (como páginas) onde o último elemento faz parte da contagem,
//e use r para medidas contínuas (como tempo) onde o evento simplesmente acaba naquele exato instante.

    sort(v.begin(), v.end());
    v.erase(unique(v.begin(),v.end()), v.end());

    int sz = v.size();
    vector<long long> contador(sz+2, 0);
    vector<long long> psum(sz+2, 0);

   for(int i=0;i<n;i++){
    long long l = events[i].first;
    long long r = events[i].second;
    int pos1 = lower_bound(v.begin(), v.end(), l) - v.begin();
    int pos2 = lower_bound(v.begin(), v.end(), r) - v.begin();
    contador[pos1]++;
    contador[pos2]--;
   }

   psum[0] = contador[0];
   for(int i=1;i<=sz;i++){
       //ficar atento se i nao pode ser negativo
    psum[i] = contador[i] + psum[i-1];
   }



// =====================================================================
// COMO DESCOMPRIMIR E ACHAR OS PONTOS REAIS COM 'K' SOBREPOSIÇÕES
// =====================================================================
// Quando usamos compressão, o valor de psum[i] não representa apenas um ponto, 
// mas sim o estado de TODO O INTERVALO que vai da coordenada real v[i] 
// até um instante antes do próximo evento, em v[i+1] - 1.

// REGRA DE OURO PARA O LIMITE SUPERIOR (R):
// -> Use r+1 para itens discretos (páginas, cadeiras, índices) 
//    onde o último elemento faz parte da contagem.
// -> Use r para medidas contínuas (tempo, distância) 
//    onde o evento simplesmente acaba naquele exato instante.

// OBSERVAÇÃO SOBRE O DOMÍNIO:
// Se o problema tem um limite fixo (ex: páginas de 1 a M), 
// lembre-se de dar push_back(1) e push_back(m+1) no vetor 'v' antes de comprimir!

// EXEMPLO PRÁTICO:
// Descobrir o primeiro e o último ponto do intervalo contínuo 
// que possui exatamente K = 0 sobreposições, limitado até o valor 'm':

ll start = -1;
ll end = -1;

// O loop DEVE ir até sz - 1 (tamanho original do vetor v sem duplicatas).
// Isso é necessário porque acessamos v[i+1] para fechar o intervalo.
// Se iterar pelo tamanho de psum, vai acessar lixo de memória e dar WA/Segfault.
for(ll i = 0; i < sz - 1; i++){
    
    // Só analisamos os pontos que estão dentro do nosso domínio válido
    if(v[i] <= m){
        
        // Achamos um intervalo com exatamente a quantidade de sobreposições que queremos (K = 0)
        if(psum[i] == 0){
            
            // Se for o primeiro que encontramos, marcamos o início
            if(start == -1){
                start = v[i];
            }
            
            // Atualizamos o final continuamente. 
            // O intervalo em que psum[i] é válido termina sempre em v[i+1] - 1
            end = v[i+1] - 1;
        }
    }
}

// Resposta: o tamanho total desse buraco seria (end - start + 1)
