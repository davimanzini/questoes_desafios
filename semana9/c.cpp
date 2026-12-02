#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 2e5 + 5;
ll t[4 * MAXN];    //vetor da arvore guarda as somas
ll lazy[4 * MAXN]; //soma pendente, comeca com 0
ll sety[4 * MAXN]; //valor novo pendente, -1 pra nada pendente

void build(vector<ll> &vet, int ti, int tl, int tr){
    
    if(tl == tr){
        t[ti] = vet[tl];
        return;
    }

    int tm = (tl + tr) / 2;

    build(vet, ti * 2, tl, tm);
    build(vet, ti * 2 + 1, tm + 1, tr);

    t[ti] = t[ti * 2] + t[ti * 2 + 1];
}

void push(int ti, int tl, int tm, int tr) {
    
    //primeiro empurra atribuicao se tiver
    if (sety[ti] != -1) {
        //esquerdo- intervalo [tl, tm] -> tamanho (tm - tl + 1)
        t[ti * 2] = sety[ti] * (tm - tl + 1);
        sety[ti * 2] = sety[ti];
        lazy[ti * 2] = 0; //atribuicao apaga qualquer soma antiga pendente

        //direito - intervalo [tm + 1, tr] -> tamanho (tr - tm)
        t[ti * 2 + 1] = sety[ti] * (tr - tm);
        sety[ti * 2 + 1] = sety[ti];
        lazy[ti * 2 + 1] = 0;

        sety[ti] = -1; //limpa o bilhete do pai
    }

    //depois empurra a soma (lazy) se tiver
    if (lazy[ti] != 0) {
        t[ti * 2] += lazy[ti] * (tm - tl + 1);
        lazy[ti * 2] += lazy[ti];

        t[ti * 2 + 1] += lazy[ti] * (tr - tm);
        lazy[ti * 2 + 1] += lazy[ti];

        lazy[ti] = 0; //limpa o bilhete do pai
    }
}

//somar val em todos os elementos do intervalo l, r
void add_range(int l, int r, ll val, int ti, int tl, int tr) {
    if (l > r) return;

    if (l == tl && r == tr) {
        t[ti] += val * (tr - tl + 1);
        lazy[ti] += val;
        return;
    }

    int tm = (tl + tr) / 2;
    push(ti, tl, tm, tr); //empurra pendencias antes de descer

    add_range(l, min(r, tm), val, ti * 2, tl, tm);
    add_range(max(l, tm + 1), r, val, ti * 2 + 1, tm + 1, tr);

    t[ti] = t[ti * 2] + t[ti * 2 + 1];
}

//atribuir val p elementos de l, r
void set_range(int l, int r, ll val, int ti, int tl, int tr) {
    if (l > r) return;

    if (l == tl && r == tr) {
        t[ti] = val * (tr - tl + 1);
        sety[ti] = val;
        lazy[ti] = 0; //atribuicao apaga qualquer soma pendente nesse no
        return;
    }

    int tm = (tl + tr) / 2;
    push(ti, tl, tm, tr); //empurra pendencias antes de descer

    set_range(l, min(r, tm), val, ti * 2, tl, tm);
    set_range(max(l, tm + 1), r, val, ti * 2 + 1, tm + 1, tr);

    t[ti] = t[ti * 2] + t[ti * 2 + 1];
}

//calcular a soma no intervalo l, r
ll query(int l, int r, int ti, int tl, int tr) {
    if (l > r) return 0; //elemento neutro da soma

    if (l == tl && r == tr) return t[ti];

    int tm = (tl + tr) / 2;
    push(ti, tl, tm, tr); //empurra pendencias antes de descer nos filhos

    ll esq = query(l, min(r, tm), ti * 2, tl, tm);
    ll dir = query(max(l, tm + 1), r, ti * 2 + 1, tm + 1, tr);

    return esq + dir;
}

int main(){
    cin.tie(0);
    ios_base::sync_with_stdio(0);

    //preenche todo o vetor sety com -1 (nenhuma atribuicao pendente)
    memset(sety, -1, sizeof(sety));

    int tam, numConsultas;
    cin >> tam >> numConsultas;

    vector<ll> vet(tam + 1);
    for(int i = 1; i <= tam; ++i){
        cin >> vet[i];
    }

    build(vet, 1, 1, tam);

    for(int i = 0; i < numConsultas; ++i){

        int tipo, a, b;
        cin >> tipo >> a >> b;

        if(tipo == 3){
            ll ans = query(a, b, 1, 1, tam);
            cout << ans << '\n';
        }
        else{
            ll x;
            cin >> x;

            if(tipo == 1) add_range(a, b, x, 1, 1, tam);
            else set_range(a, b, x, 1, 1, tam);
        }
    }
}