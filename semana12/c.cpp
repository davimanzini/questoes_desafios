#include<bits/stdc++.h>
using namespace std;

using ll = long long;

//8 digitos de 2 a 9
const int S = 8;
const int MOD = 1e9 + 7;

string mapa = "22233344455566677778889999";

struct trie{
    int nxt[S];
    int fim;
    
    trie(){
        memset(nxt, -1, sizeof(nxt));
        fim = 0; //no lugar de bool leaf
    }
};

vector<trie> t(1);

void ins(const string& palavra){
    
    int u = 0; //comeca sempre da raiz (como se fosse sala 0)

    for(char c : palavra){
        int ch = mapa[c - 'a'] - '2'; //descobre qual das oito portas usar

        //se ainda n usamos essa porta, criamos uma "sala" nova
        if(t[u].nxt[ch] == -1){
            t[u].nxt[ch] = t.size(); //a porta aponta para o proximo indice livre do vetor
            t.push_back(trie());     //coloca de fato a sala nova no final do vetor
        }

        u = t[u].nxt[ch]; //atravessa a porta e vai para a proxima sala
    }

    t[u].fim++; //teminou uma palavra e registra que mais uma palavra termina nessa "sala"
}

int main(){

    cin.tie(0);
    ios_base::sync_with_stdio(0);

    int n;
    string telefone;
    cin >> n >> telefone;

    int k;
    cin >> k;
    for(int i = 0; i < k; ++i){
        
        int m;
        string palavra;
        cin >> m >> palavra;
        ins(palavra);
    }

    //dp[i] = quantas maneiras de montar os primeiros i digitos do telefone
    vector<ll> dp(n + 1, 0);
    dp[0] = 1;

    for(int i = 0; i < n; ++i){
        if (dp[i] == 0) continue; //n tem como chegar na posicao i

        int u = 0; //volta para a raiz da trei
        for(int j = i; j < n; ++j){
            
            int ch = telefone[j] - '2';
            if (t[u].nxt[ch] == -1) break; //nenhuma palavra continua por aqui

            u = t[u].nxt[ch];
            if(t[u].fim > 0){
                dp[j + 1] = (dp[j + 1] + dp[i] * t[u].fim) % MOD;
            }
        }
    }

    cout << dp[n] << '\n';
}