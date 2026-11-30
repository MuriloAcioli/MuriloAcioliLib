// ----------------------------------------------------------------------------
//  ALGORITMO DE KADANE - Maior Soma de Subarray Contiguo  (O(N))
// ----------------------------------------------------------------------------
//  Encontra a maior soma possivel de um subarray nao-vazio continuo em 'v'.
//  Funciona mesmo se todos os elementos forem negativos (retorna o maior deles).
ll kadane(const vector<ll>& v) {
    int n = v.size();
    ll answ = v[0];
    ll curr = v[0];
    for (int i = 1; i < n; i++) {
        curr = max(v[i], curr + v[i]);
        answ = max(answ, curr);
    }
    return answ;
}

// ----------------------------------------------------------------------------
//  KADANE CIRCULAR - Maior Soma de Subarray em Vetor Circular  (O(N))
// ----------------------------------------------------------------------------
//  Ideia: ou o subarray nao da a volta (Kadane normal), ou ele da a volta
//  pelas pontas (Soma Total - Subarray de Soma Minima no meio).
//  >>> ARMADILHA: se todos os elementos forem negativos, retorna max_kadane
//      direto para nao devolver subarray vazio (soma 0). <<<

ll kadaneCircular(const vector<ll>& v) {
    int n = v.size();
    ll total = 0;
    ll max_ans = v[0], max_curr = 0;
    ll min_ans = v[0], min_curr = 0;

    for (int i = 0; i < n; i++) {
        total += v[i];

        // Kadane normal (maior soma)
        max_curr = max(v[i], max_curr + v[i]);
        max_ans = max(max_ans, max_curr);

        // Kadane invertido (menor soma)
        min_curr = min(v[i], min_curr + v[i]);
        min_ans = min(min_ans, min_curr);
    }

    // Se todos os numeros forem negativos, max_ans eh o maior elemento
    if (max_ans < 0) return max_ans;

    return max(max_ans, total - min_ans);
}
