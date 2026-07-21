#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
using tii = tuple<int, int, int>;

void solve() {

    int n;
    cin >> n;

    vector<vector<int>> adj(n+1);

    for (int i=0; i<n-1; i++) {
        int t, f;
        cin >> t >> f;
        adj[t].push_back(f); adj[f].push_back(t);
    }
    vector<int> check;
    auto dfs = [&](auto &&self, int n, int p) -> void {
        check.push_back(n);
        for (auto &i : adj[n]) {
            if (i == p) continue;
            self(self, i, n);
        }
    };  
    dfs(dfs, 1, -1);
    for (int i=0; i<check.size(); i+=2) {
        if (i == check.size() - 1) {
            cout << "! " + to_string(check.back()) << endl;
            return;
        }
        cout << "? " + to_string(check[i]) + " " + to_string(check[i+1]) << endl;
        cout.flush();
        int res;
        cin >> res;
        if (res) {
            cout << "? " + to_string(check[i]) + " " + to_string(check[i]) << endl;
            cout.flush();
            cin >> res;
            cout << "! " + to_string(res ? check[i] : check[i+1]) << endl;
            return;
        } 
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--) solve();
    
    return 0;
}
