#include<bits/stdc++.h>
using namespace std;

vector<int> pre(string ne){
    
    int n = ne.size();
    vector<int> pi(n, 0);
    for (int i = 1, j = 0; i < n; i++) {
        while (j > 0 && ne[i] != ne[j]) {
            j = pi[j - 1];
        }
        if (ne[i] == ne[j]) {
            j++;
        }
        pi[i] = j;
    }
    return pi;
}

int main(){

    cin.tie(0);
    ios_base::sync_with_stdio(0);

    string papaleguas;
    cin >> papaleguas;

    vector<int> pi = pre(papaleguas);
    vector<int> ans;

    int k = pi[papaleguas.size() - 1];
    while(k > 0){
        ans.push_back(k);
        k = pi[k - 1];
    }

    reverse(ans.begin(), ans.end());

    for(int i = 0; i < ans.size(); ++i){
        cout << ans[i] << ' ';
    }    

    cout << "\n";
}