// Sweep Radial (Ordenacao angular anti-horaria sem erro de precisao)
// Complexidade: O(N log N)

ll cross(pll a, pll b) {
    return a.first * b.second - a.second * b.first;
}

// 0 -> [0, 180) graus (cima + eixo X positivo)
// 1 -> [180, 360) graus (baixo + eixo X negativo)
int half(pll p) {
    return p.second < 0 || (p.second == 0 && p.first < 0);
}

// Ordena em torno da origem (0, 0)
bool cmp_ang(pll p, pll q) {
    int hp = half(p), hq = half(q);
    if (hp != hq) return hp < hq;
    return cross(p, q) > 0;
    // Se precisar desempatar colineares pela distancia:
    // ll c = cross(p, q);
    // if (c != 0) return c > 0;
    // return p.first*p.first + p.second*p.second < q.first*q.first + q.second*q.second;
}

// Caso precise ordenar em torno de um pivo O diferente de (0, 0):
void radial_sort(vector<pll>& v, pll o = {0, 0}) {
    sort(v.begin(), v.end(), [&](pll a, pll b) {
        pll p = {a.first - o.first, a.second - o.second};
        pll q = {b.first - o.first, b.second - o.second};
        int hp = half(p), hq = half(q);
        if (hp != hq) return hp < hq;
        return cross(p, q) > 0;
    });
}
