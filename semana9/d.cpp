#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;
int t[4 * MAXN]; //vetor da arvore binaria

int sinal(int x){
    if(x > 0) return 1;
    else if(x == 0) return 0;
    else return -1;
}

//ti eh indice do no atual da arvore
//tl e tr sao inicio e fim desse intervalo
void build(vector<int> &vet, int ti, int tl, int tr){

    //caso base, nó folha
    if(tl == tr){
        t[ti] = sinal(vet[tl]);
        return;
    }

    int tm = (tl + tr) / 2;

    build(vet, ti * 2, tl, tm);
    build(vet, ti * 2 + 1, tm + 1, tr);

    t[ti] = t[ti * 2] * t[ti *2 + 1];
}

//pos eh posicao do numero a ser trocado por val
void update(int pos, int val, int ti, int tl, int tr){

    if(tl == tr){
        t[ti] = sinal(val);
        return;
    }

    int tm = (tl + tr) / 2;

    if(pos <= tm) update(pos, val, ti * 2, tl, tm);
    else update(pos, val, ti * 2 + 1, tm + 1, tr);

    t[ti] = t[ti * 2] * t[ti * 2 + 1];
}

int query(int l, int r, int ti, int tl, int tr){

    if(l > r) return 1;

    if (l == tl && r == tr) return t[ti];

    int tm = (tl + tr) / 2;

    int esq = query(l, min(r, tm), ti * 2, tl, tm);
    int dir = query(max(l, tm + 1), r, ti * 2 + 1, tm + 1, tr);

    return esq * dir;
}

int main(){

    cin.tie(0);
    ios_base::sync_with_stdio(0);

    int tam, numConsultas;
    cin >> tam >> numConsultas;

    vector<int> vet(tam + 1);

    for(int i = 1; i <= tam; ++i){
        cin >> vet[i];
    }

    build(vet, 1, 1, tam);

    for(int i = 0; i < numConsultas; ++i){

        char currQuery;
        cin >> currQuery;

        int n1, n2;
        cin >> n1 >> n2;

        if(currQuery == 'A'){
            update(n1, n2, 1, 1, tam);
        }

        else{
            int ans = query(n1, n2, 1, 1, tam);
            if(ans > 0) cout << '+';
            else if(ans == 0) cout << 0;
            else cout << '-';
        }
    }
    cout << '\n';
}