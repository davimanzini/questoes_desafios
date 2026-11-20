#include<bits/stdc++.h>
using namespace std;

int main(){

    cin.tie(0);
    ios_base::sync_with_stdio(0);

    int n;
    cin >> n;

    vector<long long> x(n);
    vector<long long> y(n);

    for(int i = 0; i < n; i++){
        cin >> x[i] >> y[i];
    }

    long long area2 = 0;
    long long limite = 0;

    for(int i = 0; i < n; i++){
        int next = (i + 1) % n;
        area2 += x[i] * y[next] - y[i] * x[next];
        limite += gcd(abs(x[next] - x[i]), abs(y[next] - y[i]));
    }

    area2 = abs(area2);
    long long dentro = (area2 - limite + 2) / 2;

    cout << dentro << " " << limite << "\n";
}