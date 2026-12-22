// E. Maximize Mex
// https://codeforces.com/problemset/problem/1139/E
#include <bits/stdc++.h>
using namespace std;

#ifdef LOCAL
#include "debug.h"
#else
#define dbg(...)
#define dbgarr(...)
#endif

#define all(v) (v).begin(), (v).end()
using ll = long long;

struct Kuhn {
    vector<vector<int>> adj;  // adj[v] = right vertices that left v can take
    vector<int> mateL, mateR; // partner of each left / right vertex, -1 if free
    vector<int> vis;          // vis[r] = id of the last search that visited r
    int search_id = 0;

    Kuhn(int L, int R) : adj(L), mateL(L, -1), mateR(R, -1), vis(R, 0) {}

    void add_edge(int l, int r) { adj[l].push_back(r); }

    bool augment(int v) {
        if (mateL[v] != -1) return true;
        search_id++;
        return dfs(v);
    }

    bool dfs(int v) {
        for (int r : adj[v]) {
            if (vis[r] == search_id) continue;
            vis[r] = search_id;
            if (mateR[r] == -1 || dfs(mateR[r])) {
                mateL[v] = r;
                mateR[r] = v;
                return true;
            }
        }
        return false;
    }
};

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> p(n), c(n);
    for (int i=0; i<n; i++) cin >> p[i];
    for (int i=0; i<n; i++) cin >> c[i];
    int d;
    cin >> d;
    int max_mex_size = min(n, m);
    int mex = 0;

    Kuhn kuhn(max_mex_size, m);

    vector<int> k(d), leave(n, -1);
    for (int i=0; i<d; i++) {
        cin >> k[i];
        leave[k[i]-1] = i;
    }

    for (int i=0; i<n; i++) if (leave[i] == -1 && p[i] < max_mex_size) kuhn.add_edge(p[i], c[i]-1);

    while (mex < max_mex_size && kuhn.augment(mex)) mex++;
    vector<int> res;

    reverse(k.begin(), k.end());

    for (auto &i : k) {
        res.push_back(mex);
        if (p[i-1] < max_mex_size) kuhn.add_edge(p[i-1], c[i-1]-1);
        while (mex < max_mex_size && kuhn.augment(mex)) mex++;
    }

    reverse(all(res));

    for (auto &i : res) cout << i << endl;

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    //cin >> t;
    while (t--) solve();

    return 0;
}
