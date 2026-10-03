#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ===================== STRING =====================
// basicamente um vector<char> com funções extras

int main(){
    string s = "banana";

    //-----leitura-----
    // cin >> s;             lê até o espaço
    // getline(cin, s);      lê a linha toda (com espaços)
    // se misturar cin >> x e getline, faça cin.ignore() antes do getline

    //-----básico-----
    int n = s.size();                   // ou s.length()
    char c = s[0];                      // 'b'
    s.push_back('!');                   // adiciona no final
    s.pop_back();                       // remove o último
    s += "xyz";                         // concatenar  O(tamanho do que adiciona)
    s = s + "a";                        // CUIDADO: cria cópia, O(N). prefira +=
    s.back(); s.front();
    s.clear(); s = "banana";

    //-----substr(pos, tamanho)-----
    string sub = s.substr(1, 3);        // "ana"  (a partir do índice 1, 3 chars)
    string fim = s.substr(2);           // "nana" (do índice 2 até o final)
    // O(tamanho do resultado)

    //-----find-----
    size_t pos = s.find("na");          // 2  (primeira ocorrência)
    pos = s.find("na", 3);              // busca a partir do índice 3 -> 4
    pos = s.rfind("na");                // última ocorrência -> 4
    if(s.find("zzz") == string::npos){  // npos = não achou
        cout << "nao achou\n";
    }
    // find_first_of("abc"): primeiro índice de qualquer um desses chars
    // find_first_not_of("a"): primeiro char diferente de 'a'

    //-----comparação-----
    // ==, !=, <, > funcionam e são lexicográficas
    bool menor = string("abc") < string("abd");   // true

    //-----erase / insert / replace-----
    s.erase(1, 2);                      // remove 2 chars a partir do índice 1
    s.insert(1, "XX");                  // insere "XX" na posição 1
    s.replace(0, 1, "ZZ");              // troca 1 char do índice 0 por "ZZ"
    s = "banana";

    //-----ordenar / inverter / unique-----
    string t = s;
    sort(t.begin(), t.end());           // "aaabnn"
    reverse(s.begin(), s.end());        // "ananab"
    // checar palíndromo:  string r = s; reverse(r.begin(), r.end()); r == s
    // checar anagrama:    sort nas duas e comparar (ou contar frequência)
    s = "banana";

    //-----conversões-----
    int a = stoi("123");                // string -> int
    ll b = stoll("1234567890123");      // string -> long long
    double d = stod("3.14");
    string x = to_string(456);          // número -> string

    //-----chars e dígitos-----
    int dig = '7' - '0';                // char -> int (7)
    char ch = '0' + 7;                  // int -> char ('7')
    int idx = 'd' - 'a';                // posição no alfabeto (3)
    char letra = 'a' + 3;               // 'd'
    isdigit('5'); isalpha('x'); islower('x'); isupper('X'); isalnum('x');
    toupper('a'); tolower('A');         // devolvem int; atribuir a char
    // maiúsculo na string toda:
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    s = "banana";

    //-----frequência de letras-----
    vector<int> freq(26, 0);
    for(char cc : s) freq[cc - 'a']++;  // só minúsculas!
    // contar uma letra: count(s.begin(), s.end(), 'a')   -> 3

    //-----split por espaço (stringstream)-----
    string linha = "ola mundo cpp";
    stringstream ss(linha);
    string palavra;
    vector<string> palavras;
    while(ss >> palavra) palavras.push_back(palavra);

    //-----prefixo / sufixo-----
    string p = "ban";
    bool prefixo = s.compare(0, p.size(), p) == 0;  // s começa com p
    // C++20: s.starts_with(p), s.ends_with(p)

    //-----subsequências/substrings-----
    // todas as substrings: dois for, O(N^2) substrings
    // string é ordenada lexicograficamente: "a" < "ab" < "b"
    return 0;
}
