// E. Control of Randomness
// https://codeforces.com/contest/2040/problem/E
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

// 64-bit Mersenne Twister seeded from the clock: different on every run, so hacks can't target a fixed seed.
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }  // uniform in [l, r]
const int mod = 998244353;

void solve() {
    int n, q;
    cin >> n >> q;
    vector<vector<int>> edges(n+1);
    for (int i=0; i<n-1; i++) {
        int p1, p2;
        cin >> p1 >> p2;
        edges[p1].push_back(p2);
        edges[p2].push_back(p1);
    }
    vector<int> par(n+1, -1);
    auto dfs = [&](int n, int p, auto &&self) -> void {
        for (auto &e : edges[n]) {
            if (e == p) continue;
            par[e] = n;
            self(e, n, self);
        }
    };
    dfs(1, -1, dfs);
    vector<pair<int, int>> queries(q);
    for (int i=0; i<q; i++) cin >> queries[i].first >> queries[i].second;
    for (auto &[v, p] : queries) {
        vector<int> trail;
        int c = v;
        while (c != -1) {
            trail.push_back(c); c = par[c];
        }
        if (trail.size()-1 <= p*2+1) {
            cout << trail.size()-1 << endl;
            continue;
        }
        
        vector<int> odd_indices;
        for (int i=1; i<trail.size()-1; i+=2) odd_indices.push_back(edges[trail[i]].size());
        sort(odd_indices.begin(), odd_indices.end(), greater());
        ll tot = 0;
        for (int i=p; i<odd_indices.size(); i++) {
            tot = (tot + (odd_indices[i]-1)*2+1)%mod;
        }
        tot = (tot + p) % mod;
        tot = (tot + trail.size()-1-odd_indices.size()) % mod;
        cout << tot << endl;

    }


}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
