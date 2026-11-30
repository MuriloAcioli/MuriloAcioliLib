// ============================================================================
//  GEOMETRY TEMPLATE - Maratona de Programacao
//  Cobre: Point, cross, CCW, distancias, Shoelace, Point-in-Polygon,
//         Convex Hull (Andrew), Haversine, classificacao de quadrilateros.
//
//  REGRA DE OURO: se as coordenadas sao INTEIRAS, use 'll' e tudo fica EXATO
//  (sem EPS, sem WA por float). So caia pra 'double' quando o problema
//  tiver coordenadas reais ou exigir distancias/angulos.
// ============================================================================

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ----------------------------------------------------------------------------
//  1. EPSILON E COMPARACAO DE FLOATS  (Dia 1)
// ----------------------------------------------------------------------------
//  Nunca compare double com '=='. Erros de arredondamento fazem 0.1+0.2 != 0.3.
//  cmp(a,b) retorna -1 se a<b, 0 se a==b, +1 se a>b, tolerando erro EPS.
const double EPS = 1e-9;

int cmp(double a, double b = 0) {
    if (a < b - EPS) return -1;
    if (a > b + EPS) return 1;
    return 0;                       // considerados iguais
}

// ----------------------------------------------------------------------------
//  1.5 KIT __int128  -- numeros gigantes (~38 digitos)
// ----------------------------------------------------------------------------
//  Use quando uma multiplicacao INTERMEDIARIA estoura 'll' (limite ~9.2e18)
//  mas o resultado caberia. Regra: se for multiplicar dois numeros ja grandes
//  (perto de 1e9+) e o produto pode passar de ~9e18, promova pra __int128.
//  ATENCAO: __int128 NAO tem cin/cout -- leia/escreva via funcoes abaixo.
typedef __int128 lll;

lll absll(lll x) { return x < 0 ? -x : x; }       // abs pra 128 bits

void print128(lll x) {                            // imprime um __int128
    if (x < 0) { putchar('-'); x = -x; }
    if (x > 9) print128(x / 10);
    putchar('0' + (int)(x % 10));
}

lll read128() {                                   // le um __int128 do stdin
    string s; cin >> s;
    lll r = 0; bool neg = (s[0] == '-');
    for (int i = neg; i < (int)s.size(); i++) r = r*10 + (s[i]-'0');
    return neg ? -r : r;
}

// ----------------------------------------------------------------------------
//  2. STRUCT POINT  (Dia 1 e 2)
// ----------------------------------------------------------------------------
//  Representa um ponto OU um vetor (a diferenca de dois pontos eh um vetor).
//  Aqui uso 'll' por padrao. Se precisar de coords reais, troque ll -> double
//  e ajuste os operadores == e < para usar cmp().
struct Point {
    ll x, y;
    Point(ll x = 0, ll y = 0) : x(x), y(y) {}

    Point operator+(const Point& p) const { return Point(x + p.x, y + p.y); }
    Point operator-(const Point& p) const { return Point(x - p.x, y - p.y); }
    Point operator*(ll k)          const { return Point(x * k, y * k); }

    // ordena por x, desempata por y. Necessario pro Convex Hull.
    bool operator<(const Point& p) const {
        return x < p.x || (x == p.x && y < p.y);
    }
    bool operator==(const Point& p) const { return x == p.x && y == p.y; }
};

// ----------------------------------------------------------------------------
//  3. DOT E CROSS PRODUCT  (Dia 2) -- O CORACAO DE TUDO
// ----------------------------------------------------------------------------
//  DOT (produto escalar): a.b = |a||b|cos(t).
//    > 0  -> angulo agudo entre os vetores
//    = 0  -> perpendiculares
//    < 0  -> angulo obtuso
ll dot(Point a, Point b) { return a.x * b.x + a.y * b.y; }

//  CROSS (produto vetorial em 2D): devolve um escalar = area assinada do
//  paralelogramo formado por OA e OB. O SINAL diz a orientacao:
//    > 0  -> B esta a ESQUERDA de OA (giro anti-horario / CCW)
//    = 0  -> O, A, B sao COLINEARES
//    < 0  -> B esta a DIREITA de OA (giro horario / CW)
ll cross(Point O, Point A, Point B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

// ----------------------------------------------------------------------------
//  4. CCW (Counter-Clockwise test)  (Dia 2)
// ----------------------------------------------------------------------------
//  So normaliza o cross para -1, 0, +1. "Andando de O para A, viro pra que
//  lado pra chegar em B?"  +1 esquerda, -1 direita, 0 reto.
//  Usado em convex hull, interseccao de segmentos, point-in-polygon, etc.
int ccw(Point O, Point A, Point B) {
    ll c = cross(O, A, B);
    return (c > 0) - (c < 0);
}

// ----------------------------------------------------------------------------
//  4.5 INTERSECCAO DE SEGMENTOS  (usa CCW)
// ----------------------------------------------------------------------------
//  q esta na bounding box do segmento [a,b]? (so faz sentido se a,b,q colineares)
bool onSeg(Point a, Point b, Point q) {
    return min(a.x, b.x) <= q.x && q.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= q.y && q.y <= max(a.y, b.y);
}
//  Os segmentos [a,b] e [c,d] se tocam em pelo menos um ponto?
//  Caso geral: c e d em lados opostos de ab E a e b em lados opostos de cd
//  (sinais de CCW diferentes). Caso colinear: testa sobreposicao pela bbox.
//  OBS: coords ate 1e9 -> cross ~1e18 cabe em ll porque CCW so usa o SINAL
//  (nao multiplica dois cross). Se for multiplicar cross, promova pra lll.
bool segInter(Point a, Point b, Point c, Point d) {
    int d1 = ccw(a, b, c), d2 = ccw(a, b, d);
    int d3 = ccw(c, d, a), d4 = ccw(c, d, b);
    if (d1 * d2 < 0 && d3 * d4 < 0) return true;   // cruzamento "limpo"
    if (d1 == 0 && onSeg(a, b, c)) return true;    // c sobre ab
    if (d2 == 0 && onSeg(a, b, d)) return true;    // d sobre ab
    if (d3 == 0 && onSeg(c, d, a)) return true;    // a sobre cd
    if (d4 == 0 && onSeg(c, d, b)) return true;    // b sobre cd
    return false;
}

// ----------------------------------------------------------------------------
//  5. DISTANCIAS  (Dia 3)
// ----------------------------------------------------------------------------
//  dist2 = distancia AO QUADRADO. Use sempre que puder! Fica em inteiro,
//  evita sqrt e EPS. Util pra comparar distancias (a<b  <=>  a^2<b^2).
ll dist2(Point a, Point b) {
    ll dx = a.x - b.x, dy = a.y - b.y;
    return dx * dx + dy * dy;
}
double dist(Point a, Point b) { return sqrt((double)dist2(a, b)); }

//  Distancia de um ponto P ao SEGMENTO ab (nao a reta infinita).
//  Projeta P sobre ab; se a projecao cai fora do segmento, usa o extremo
//  mais proximo. (Aqui em double porque envolve projecao.)
double distPointSeg(Point p, Point a, Point b) {
    if (a == b) return dist(p, a);
    ll len2 = dist2(a, b);
    double t = (double)dot(p - a, b - a) / len2; // parametro da projecao
    if (t < 0) return dist(p, a);                // antes de 'a'
    if (t > 1) return dist(p, b);                // depois de 'b'
    Point proj((ll)(a.x + t*(b.x-a.x)), (ll)(a.y + t*(b.y-a.y)));
    return dist(p, proj);
}

//  TRIANGULO RETANGULO: ABC tem angulo reto se dois lados sao perpendiculares,
//  ou seja, o DOT dos dois vetores que saem de um vertice eh zero.
//  Retorna false se o triangulo for degenerado (area zero / colinear).
bool isRight(Point a, Point b, Point c) {
    if (cross(a, b, c) == 0) return false;       // degenerado, nao conta
    return dot(b - a, c - a) == 0                // angulo reto no vertice A
        || dot(a - b, c - b) == 0                // no vertice B
        || dot(a - c, b - c) == 0;               // no vertice C
}

// ----------------------------------------------------------------------------
//  6. AREA DE POLIGONO - SHOELACE (Formula do Cadarco)  (Dia 4)
// ----------------------------------------------------------------------------
//  Soma cruzada das coordenadas dos vertices consecutivos.
//  Retorna 2*area ASSINADA (positiva se os vertices estao em CCW, negativa
//  se CW). Area real = abs(area2)/2.0.  Funciona pra QUALQUER poligono simples.
ll area2(vector<Point>& p) {
    ll a = 0; int n = p.size();
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        a += p[i].x * p[j].y - p[j].x * p[i].y;
    }
    return a;                       // area = abs(a) / 2.0
}

//  area2 SEGURA contra overflow: use quando coords sao grandes (ate ~1e9) e/ou
//  ha muitos vertices. Retorna 2*area assinada em __int128. Imprima com
//  print128(absll(area2_big(p))). (Ex: questao "area de poligono" com 1e9.)
lll area2_big(vector<Point>& p) {
    lll a = 0; int n = p.size();
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        a += (lll)p[i].x * p[j].y - (lll)p[j].x * p[i].y;
    }
    return a;
}

// ----------------------------------------------------------------------------
//  7. POINT IN POLYGON - Ray Casting  (Dia 4)
// ----------------------------------------------------------------------------
//  Dispara um raio horizontal a partir de q e conta quantas arestas ele cruza.
//  Impar = dentro, par = fora. Trata a borda separadamente.
//  Retorna: 0 = fora, 1 = dentro, 2 = exatamente na borda.
int inPoly(vector<Point>& poly, Point q) {
    int n = poly.size(), cnt = 0;
    for (int i = 0; i < n; i++) {
        Point a = poly[i], b = poly[(i + 1) % n];
        // q esta sobre a aresta ab?  (colinear + dentro da bounding box)
        if (cross(a, b, q) == 0 &&
            min(a.x, b.x) <= q.x && q.x <= max(a.x, b.x) &&
            min(a.y, b.y) <= q.y && q.y <= max(a.y, b.y)) return 2;
        // a aresta cruza a linha horizontal de q?
        if ((a.y > q.y) != (b.y > q.y)) {
            double xint = (double)(b.x - a.x) * (q.y - a.y) / (b.y - a.y) + a.x;
            if (q.x < xint) cnt ^= 1;
        }
    }
    return cnt;
}

// ----------------------------------------------------------------------------
//  8. CONVEX HULL - Andrew's Monotone Chain  (Dia 5) -- O CHEFE FINAL
// ----------------------------------------------------------------------------
//  Ideia: ordena os pontos por (x,y). Constroi a "casca de baixo" varrendo da
//  esquerda pra direita e a "casca de cima" da direita pra esquerda, sempre
//  removendo pontos que fariam um giro "errado" (teste CCW).
//  Retorna os vertices do fecho em ordem ANTI-HORARIA (CCW), sem repetir o
//  primeiro ponto no fim.
//
//  >>> ARMADILHA: o '<= 0' abaixo DESCARTA pontos colineares na borda do hull.
//      Se o problema PEDIR pra manter pontos colineares, troque '<= 0' por
//      '< 0' nas DUAS linhas. <<<
vector<Point> convexHull(vector<Point> P) {
    int n = P.size(), k = 0;
    if (n < 3) return P;
    sort(P.begin(), P.end());
    vector<Point> H(2 * n);
    // casca inferior
    for (int i = 0; i < n; i++) {
        while (k >= 2 && cross(H[k-2], H[k-1], P[i]) <= 0) k--;
        H[k++] = P[i];
    }
    // casca superior
    for (int i = n - 2, t = k + 1; i >= 0; i--) {
        while (k >= t && cross(H[k-2], H[k-1], P[i]) <= 0) k--;
        H[k++] = P[i];
    }
    H.resize(k - 1);
    return H;
}

//  Perimetro de um poligono (util com o resultado do hull).
double perimeter(vector<Point>& p) {
    double per = 0; int n = p.size();
    for (int i = 0; i < n; i++) per += dist(p[i], p[(i + 1) % n]);
    return per;
}

// ----------------------------------------------------------------------------
//  9. HAVERSINE - Distancia em Grande Circulo  (Dia 6)
// ----------------------------------------------------------------------------
//  Distancia "na superficie" entre dois pontos da Terra dados em GRAUS
//  (latitude, longitude). R = raio da Terra (~6371 km, confira a unidade
//  pedida no problema!).
//  >>> ARMADILHA CLASSICA: converter graus -> radianos. Esquecer disso = WA. <<<
double haversine(double lat1, double lon1, double lat2, double lon2,
                 double R = 6371.0) {
    double toRad = M_PI / 180.0;
    lat1 *= toRad; lon1 *= toRad; lat2 *= toRad; lon2 *= toRad;
    double dlat = lat2 - lat1, dlon = lon2 - lon1;
    double a = sin(dlat/2)*sin(dlat/2)
             + cos(lat1)*cos(lat2)*sin(dlon/2)*sin(dlon/2);
    return 2 * R * asin(sqrt(a));
}

// ----------------------------------------------------------------------------
//  10. CLASSIFICAR QUADRILATERO  (Questao E - "Determine the Shape")
// ----------------------------------------------------------------------------
//  Recebe 4 pontos QUAISQUER. Passos:
//    (1) tira o fecho convexo -> garante ordem sem arestas cruzadas.
//        Se nao der 4 vertices, os pontos sao colineares/coincidentes.
//    (2) compara os 4 lados (distancia AO QUADRADO, exata) e as 2 diagonais.
//  Quadrado : 4 lados iguais E 2 diagonais iguais.
//  Losango  : 4 lados iguais E diagonais diferentes.
//  Retangulo: lados opostos iguais E 2 diagonais iguais.
//  (Para "paralelogramo" generico: lados opostos iguais, diagonais diferentes.)
string classify(vector<Point> pts) {
    vector<Point> h = convexHull(pts);
    if (h.size() != 4) return "Nao eh quadrilatero simples";
    ll s0 = dist2(h[0], h[1]), s1 = dist2(h[1], h[2]);
    ll s2 = dist2(h[2], h[3]), s3 = dist2(h[3], h[0]);
    ll d0 = dist2(h[0], h[2]), d1 = dist2(h[1], h[3]); // diagonais
    bool todosLados = (s0==s1 && s1==s2 && s2==s3);
    bool ladosOpostos = (s0==s2 && s1==s3);
    bool diagIguais = (d0==d1);
    if (todosLados && diagIguais)    return "Quadrado";
    if (todosLados)                  return "Losango";
    if (ladosOpostos && diagIguais)  return "Retangulo";
    if (ladosOpostos)                return "Paralelogramo";
    return "Quadrilatero generico";
}

// ----------------------------------------------------------------------------
//  6.5 PONTOS INTEIROS NA BORDA E DENTRO - Teorema de Pick  (Dia 4)
// ----------------------------------------------------------------------------
//  Conta quantos pontos de coordenadas INTEIRAS existem exatamente sobre a
//  borda de um poligono simples (vertices inteiros).
//  Formula: cada aresta AB tem gcd(|dx|, |dy|) pontos inteiros (incluindo A,
//  excluindo B, para nao contar vertices duas vezes).
ll boundaryPoints(vector<Point>& p) {
    ll b = 0; int n = p.size();
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        b += gcd(abs(p[j].x - p[i].x), abs(p[j].y - p[i].y));
    }
    return b;
}

//  Teorema de Pick: Area = I + B/2 - 1  =>  I = (2*Area - B + 2) / 2.
//  Retorna {pontos_estritamente_dentro, pontos_na_borda}.
//  >>> ARMADILHA: se coords forem grandes (~1e9), troque area2(p) por
//      (lll)absll(area2_big(p)) para nao dar overflow antes de dividir por 2. <<<
pair<ll, ll> latticePoints(vector<Point>& p) {
    ll a2 = abs(area2(p));
    ll b = boundaryPoints(p);
    ll inside = (a2 - b + 2) / 2;
    return {inside, b};
}

// ----------------------------------------------------------------------------
//  8.5 SWEEP RADIAL - Ordenacao Angular Anti-Horaria  (Dia 5)
// ----------------------------------------------------------------------------
//  Ideia: ordena pontos ao redor de um pivo O de 0 a 360 graus (comecando do
//  eixo X positivo -> direita -> e girando CCW) sem usar atan2 (zero erro de
//  precisao de double).
//
//  Divide o plano em duas metades para o cross nao se confundir acima de 180:
//    0 -> [0, 180) graus (metade de cima + eixo X positivo)
//    1 -> [180, 360) graus (metade de baixo + eixo X negativo)
int half(Point p) {
    return p.y < 0 || (p.y == 0 && p.x < 0);
}

//  Comparador para ordenar vetores em torno da ORIGEM (0,0).
//  >>> ARMADILHA: NUNCA deixe o proprio pivo (0,0) dentro do vetor! <<<
bool cmpAng(Point p, Point q) {
    int hp = half(p), hq = half(q);
    if (hp != hq) return hp < hq;
    return cross(Point(0, 0), p, q) > 0;
    // Se precisar desempatar colineares pela distancia ao pivo:
    // ll c = cross(Point(0, 0), p, q);
    // if (c != 0) return c > 0;
    // return dist2(Point(0, 0), p) < dist2(Point(0, 0), q);
}

//  Ordena 'pts' em torno de um pivo 'O' qualquer (padrao: origem).
//  DICA: se for usar two pointers circular (janela de angulo), duplique o
//  vetor apos ordenar: pts.insert(pts.end(), pts.begin(), pts.end());
void radialSort(vector<Point>& pts, Point O = Point(0, 0)) {
    sort(pts.begin(), pts.end(), [&](Point a, Point b) {
        Point p = a - O, q = b - O;
        int hp = half(p), hq = half(q);
        if (hp != hq) return hp < hq;
        return cross(Point(0, 0), p, q) > 0;
    });
}

// Devolve o menor angulo entre A e B em radianos [0, PI]
double angle(Point A, Point B) {
    return atan2((double)abs(cross(Point(0, 0), A, B)), (double)dot(A, B));
}


// ----------------------------------------------------------------------------
//  COMPARACAO EXATA DE MENOR ANGULO ENTRE PARES DE VETORES  (O(1), sem double)
// ----------------------------------------------------------------------------
//  Retorna true se o menor angulo nao-orientado entre (a, b) for ESTRITAMENTE
//  MENOR que o menor angulo entre (c, d), considerando angulos em [0, PI].
//
//  Logica matematica:
//    Como cos(theta) eh estritamente decrescente em [0, PI], menor angulo
//    equivale a MAIOR cos(theta) = dot(u, v) / (|u| * |v|).
//    1) Compara primeiro o sinal do dot (agudo > reto > obtuso).
//    2) Se tiverem o mesmo sinal, eleva ao quadrado e multiplica cruzado
//       para evitar raiz quadrada e divisao:
//         s1 * d1^2 * |c|^2 * |d|^2  >  s2 * d2^2 * |a|^2 * |b|^2
//       (manter o sinal s1/s2 preserva a ordem correta quando ambos sao obtusos).
//
//  Requer: typedef __int128 lll; (valores chegam a ~10^33 para coords <= 10^4).
// ----------------------------------------------------------------------------
bool smallerAngle(Point a, Point b, Point c, Point d) {
    lll d1 = dot(a, b), d2 = dot(c, d);
    int s1 = (d1 > 0) - (d1 < 0);
    int s2 = (d2 > 0) - (d2 < 0);
    if (s1 != s2) return s1 > s2;

    lll len1 = (lll)dist2(a) * dist2(b);
    lll len2 = (lll)dist2(c) * dist2(d);
    return s1 * d1 * d1 * len2 > s2 * d2 * d2 * len1;
}


// ----------------------------------------------------------------------------
//  EXEMPLO DE USO / TESTE RAPIDO
// ----------------------------------------------------------------------------
int main() {
    vector<Point> sq = {Point(0,0), Point(2,0), Point(2,2), Point(0,2)};
    cout << "Forma: " << classify(sq) << "\n";          // Quadrado
    cout << "Area : " << abs(area2(sq)) / 2.0 << "\n";  // 4

    vector<Point> pts = {Point(0,0),Point(1,1),Point(2,2),
                         Point(2,0),Point(0,2),Point(1,0)};
    vector<Point> h = convexHull(pts);
    cout << "Hull tem " << h.size() << " vertices\n";

    Point q(1,1);
    cout << "Ponto (1,1) no quadrado: " << inPoly(sq, q) << "\n"; // 1
    return 0;
}
