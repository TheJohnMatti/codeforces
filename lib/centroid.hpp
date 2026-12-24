#pragma once
#include <bits/stdc++.h>
using namespace std;

/* Centroid decomposition, O(n log n) plus your work. Vertices are 0-indexed.
 * Calls f(c) once per vertex c, as the centroid of its current piece. f must handle every path through c.
 *
 *   Centroid cd(adj);
 *   cd.run([&](int c) { ... });
 *
 * Inside f: never step onto u with cd.removed[u] (c itself is not removed yet), and keep the cost
 * near O(piece size), so undo your insertions instead of clearing arrays of size n.
 * cd.par[c] = the centroid of the piece that c's piece came from (-1 for the first): the centroid tree. */
struct Centroid {
    vector<vector<int>> adj;
    vector<int> sz, par;
    vector<bool> removed;

    Centroid(const vector<vector<int>>& _adj)
        : adj(_adj), sz(adj.size()), par(adj.size(), -1), removed(adj.size(), false) {}

    template<typename F>
    void run(F f) {
        fill(removed.begin(), removed.end(), false);
        if (!adj.empty()) decompose(0, -1, f);
    }

private:
    int calc_size(int v, int p) {
        sz[v] = 1;
        for (int u : adj[v]) if (u != p && !removed[u]) sz[v] += calc_size(u, v);
        return sz[v];
    }

    int find_centroid(int v, int p, int total) {  // walk toward any child that's too big
        for (int u : adj[v])
            if (u != p && !removed[u] && sz[u] * 2 > total) return find_centroid(u, v, total);
        return v;
    }

    template<typename F>
    void decompose(int v, int from, F& f) {
        int c = find_centroid(v, -1, calc_size(v, -1));
        par[c] = from;
        f(c);
        removed[c] = true;
        for (int u : adj[c]) if (!removed[u]) decompose(u, c, f);
    }
};
