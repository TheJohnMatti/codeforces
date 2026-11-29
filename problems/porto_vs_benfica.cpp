// E. Porto Vs. Benfica
// https://codeforces.com/problemset/problem/2068/E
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

void solve() {
    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> edges(n+1);
    for (int i=0; i<m; i++) {
        int p1, p2;
        cin >> p1 >> p2;
        edges[p1].push_back({p2, i});
        edges[p2].push_back({p1, i});
    }

    vector<int> par(n+1, -1), queue = {n}, dist(n+1, INT_MAX), rev;
    dist[n] = 0;
    while (queue.size()) {
        vector<int> new_queue;
        for (auto &i : queue) {
            rev.push_back(i);
            for (auto &j : edges[i]) {
                if (dist[j.first] != INT_MAX) continue;
                dist[j.first] = dist[i] + 1;
                new_queue.push_back(j.first);
                par[j.first] = i;
            }
        }
        queue = std::move(new_queue);
    }

    vector<set<pair<int, int>>> S(n+1);
    vector<int> g(n+1, INT_MAX);

    auto toggle = [&](set<pair<int, int>> &st, pair<int, int> el) {
        if (!st.insert(el).second) st.erase(el);
    };

    for (int i=n-1; i>=0; i--) {
        int node = rev[i];
        for (auto &edge : edges[node]) {
            if (par[node] == edge.first || par[edge.first] == node) continue;
            toggle(S[node], {dist[node]+dist[edge.first]+1, edge.second});
        }
        if (!S[node].empty()) g[node] = S[node].begin()->first-dist[node];
        if (par[node] != -1 && S[node].size() > S[par[node]].size()) {
            swap(S[node], S[par[node]]);
        }
        for (auto &e : S[node]) toggle(S[par[node]], e);
    }

    vector<int> f(n+1, INT_MAX); f[n] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, n});
    while (pq.size()) {
        auto [fu, u] = pq.top(); pq.pop();
        if (fu != f[u]) continue;
        for (auto &edge : edges[u]) {
            int c = max(g[edge.first], 1+fu);
            if (c < f[edge.first]) {
                f[edge.first] = c;
                pq.push({c, edge.first});
            }
        }
    }
    cout << (f[1] == INT_MAX ? -1 : f[1]) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    //cin >> t;
    while (t--) solve();

    return 0;
}
