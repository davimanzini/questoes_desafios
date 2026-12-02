#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll P = 31;
const ll M = 1e9 + 9;

int n;
vector<ll> ps, h1, h2;

//testa se a substring s[l..r] eh palindromo com o roling hash
bool eh_palindromo(int l, int r){
    int rl = n - 1 - r; //inicio correspondente na string invertida
    int rr = n - 1 - l; //fim correspondente na string invertida

    ll val1 = (h1[r + 1] - h1[l] + M) % M;
    ll val2 = (h2[rr + 1] - h2[rl] + M) % M;

    //alinha as potencias de P antes de comparar
    return (val1 * ps[rl]) % M == (val2 * ps[l]) % M;
}

int main(){
    
    cin.tie(0);
    ios_base::sync_with_stdio(0);

    string s;
    cin >> s;
    n = s.size();

    string rev = s;
    reverse(rev.begin(), rev.end());

    //pre calcula as potencias de p e os hashes de prefixo de s e rev
    ps.assign(n + 1, 1);
    h1.assign(n + 1, 0);
    h2.assign(n + 1, 0);

    for(int i = 1; i <= n; ++i){
        ps[i] = (ps[i - 1] * P) % M;
    }

    for(int i = 0; i < n; ++i){
        h1[i + 1] = (h1[i] + (s[i] - 'a' + 1) * ps[i]) % M;
        h2[i + 1] = (h2[i] + (rev[i] - 'a' + 1) * ps[i]) % M;
    }

    int best_l = 0, best_tam = 1;

    //testa palindromos de tam impar centrados em i
    int r_impar = 0;
    for(int i = 0; i < n; ++i){
        
        while(i - (r_impar + 1) >= 0 && i + (r_impar + 1) < n &&
               eh_palindromo(i - (r_impar + 1), i + (r_impar + 1))) {
            r_impar++;
            int tam_atual = 2 * r_impar + 1;
            
            if(tam_atual > best_tam){
                best_tam = tam_atual;
                best_l = i - r_impar;
            }
        }
    }

    //testa palindromos de tamanho par centrados entre i e i + 1
    int r_par = 0;

    for(int i = 0; i < n; ++i){

        while(i - r_par >= 0 && i + 1 + r_par < n &&
               eh_palindromo(i - r_par, i + 1 + r_par)){
            r_par++;
            int tam_atual = 2 * r_par;
            
            if (tam_atual > best_tam) {
                best_tam = tam_atual;
                best_l = i - r_par + 1;
            }
        }
    }

    cout << s.substr(best_l, best_tam) << '\n';
}