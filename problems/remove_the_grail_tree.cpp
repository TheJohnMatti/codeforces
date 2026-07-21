#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n+1);
    vector<int> val(n+1);
    for (int i=0; i<n; i++) {cin >> val[i+1]; val[i+1]%=2;}
    for (int i=0; i<n-1; i++) {
        int f, t;
        cin >> f >> t;
        adj[f].push_back(t); adj[t].push_back(f);
    }
    bool fail = 0;
    vector<int> dp(n+1);
    auto dfs = [&](auto &&self, int n, int p) -> int {
        if (fail) return 0;
        int res = 0, sm = 0;
        bool three_state = 0;
        for (auto &i : adj[n]) {
            if (i == p) continue;
            int v = self(self, i, n);
            if (v&1) sm ^= val[i];
            if (v==3 && val[i]==1) three_state=1;
        }
        if (sm != val[n] || three_state) res |= 1;
        if (p==-1) {
            if (res == 0) fail = 1;
            dp[n] = res;
            return res;
        }
        sm ^= val[p];
        if (sm != val[n] || three_state) res |= 2;
        if (res == 0) fail = 1;
        dp[n] = res;
        return res;
    };
    dfs(dfs, 1, -1);
    cout << (fail ? "NO" : "YES") << endl;
    if (!fail) {
        auto dfs2 = [&](auto &&self, int u, int p, bool p_is_neighbor) -> void {
            vector<int> before, after;
            vector<int> flexible_candidates;
            int current_sm = 0;
            if (p_is_neighbor && p != -1) current_sm ^= val[p];

            for (auto &v : adj[u]) {
                if (v == p) continue;
                if (dp[v] == 2) {
                    before.push_back(v);
                } else if (dp[v] == 1) {
                    after.push_back(v);
                    current_sm ^= val[v];
                } else {
                    after.push_back(v);
                    current_sm ^= val[v];
                    if (val[v] == 1) flexible_candidates.push_back(v);
                }
            }
            if (current_sm == val[u]) {
                int swap_v = flexible_candidates.back();
                for (auto it = after.begin(); it != after.end(); ++it) {
                    if (*it == swap_v) {
                        after.erase(it);
                        break;
                    }
                }
                before.push_back(swap_v);
            }
            for (auto v : before) self(self, v, u, true);
            cout << u << " ";
            for (auto v : after) self(self, v, u, false);
        };
        dfs2(dfs2, 1, -1, false);
        cout << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
