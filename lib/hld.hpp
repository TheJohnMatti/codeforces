#pragma once
#include <bits/stdc++.h>
using namespace std;

/* Heavy-light decomposition: turns tree paths and subtrees into index ranges for any range structure.
 * Vertices are 0-indexed. Vertex v lives at index pos[v] in 0..n-1.
 * EDGES = true: an edge's value lives at its deeper endpoint (edge_pos), and ranges skip the LCA / subtree root.
 *
 *   HLD hld(adj);                          // or HLD hld(adj, root, true) for values on edges
 *   seg.update(hld.pos[v], x);             // edges: seg.update(hld.edge_pos(u, v), x)
 *   hld.for_path(u, v, [&](int l, int r, bool up) { res += seg.query(l, r); });
 *   hld.for_subtree(v, [&](int l, int r) { seg.range_add(l, r, x); });
 *
 * for_path gives O(log n) ranges in order from u to v. up = true means the path walks that range from r
 * down to l (toward the root), so order-sensitive merges must flip it. Sum / max / xor can ignore it. */
struct HLD {
    int n;
    bool EDGES;
    vector<int> par, depth, sz, head, pos;
    vector<int> at;  // at[pos[v]] = v

    HLD(const vector<vector<int>>& adj, int root = 0, bool edges = false)
        : n(adj.size()), EDGES(edges), par(n, -1), depth(n), sz(n, 1), head(n), pos(n), at(n) {
        vector<int> order{root}, heavy(n, -1);
        order.reserve(n);
        for (int i = 0; i < (int)order.size(); i++) {  // parents come before children, no recursion
            int v = order[i];
            for (int u : adj[v]) if (u != par[v]) {
                par[u] = v;
                depth[u] = depth[v] + 1;
                order.push_back(u);
            }
        }
        for (int i = n - 1; i > 0; i--) {
            int v = order[i], p = par[v];
            sz[p] += sz[v];
            if (heavy[p] == -1 || sz[v] > sz[heavy[p]]) heavy[p] = v;
        }
        head[root] = root;
        for (int v : order) {  // heavy child right after v, then each light subtree as one block
            at[pos[v]] = v;
            int nxt = pos[v] + 1;
            if (heavy[v] != -1) {
                head[heavy[v]] = head[v];
                pos[heavy[v]] = nxt;
                nxt += sz[heavy[v]];
            }
            for (int u : adj[v]) if (u != par[v] && u != heavy[v]) {
                head[u] = u;
                pos[u] = nxt;
                nxt += sz[u];
            }
        }
    }

    int lca(int u, int v) const {
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) swap(u, v);
            u = par[head[u]];
        }
        return depth[u] < depth[v] ? u : v;
    }

    int dist(int u, int v) const { return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }

    int edge_pos(int u, int v) const { return max(pos[u], pos[v]); }  // u and v must be adjacent

    template<typename F>
    void for_path(int u, int v, F f) const {
        vector<pair<int, int>> down;  // v's side is found bottom-up, so save it and replay it reversed
        while (head[u] != head[v]) {
            if (depth[head[u]] >= depth[head[v]]) {
                f(pos[head[u]], pos[u], true);
                u = par[head[u]];
            } else {
                down.push_back({pos[head[v]], pos[v]});
                v = par[head[v]];
            }
        }
        bool up = pos[u] > pos[v];
        int l = min(pos[u], pos[v]) + EDGES, r = max(pos[u], pos[v]);
        if (l <= r) f(l, r, up);
        for (int i = (int)down.size() - 1; i >= 0; i--) f(down[i].first, down[i].second, false);
    }

    template<typename F>
    void for_subtree(int v, F f) const {
        int l = pos[v] + EDGES, r = pos[v] + sz[v] - 1;
        if (l <= r) f(l, r);
    }
};
