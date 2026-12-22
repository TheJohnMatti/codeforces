#pragma once
#include <bits/stdc++.h>
using namespace std;

/* Kuhn's bipartite matching. Left side 0..L-1, right side 0..R-1.
 * augment(v): O(E), true if left vertex v ends up matched. Matched left vertices never become unmatched.
 * max_matching(): O(L * E).
 * Edges can be added at any time and the matching stays valid. Removing edges is not supported. */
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

    int max_matching() {
        int res = 0;
        for (int v = 0; v < (int)adj.size(); v++) res += augment(v);
        return res;
    }

private:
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
