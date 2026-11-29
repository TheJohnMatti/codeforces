// D. The Strongest Build
// https://codeforces.com/contest/1574/problem/D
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
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
long long rnd(long long l, long long r) { return uniform_int_distribution<long long>(l, r)(rng); }

void solve() {
    int n;
    cin >> n;
    vector<vector<int>> slots(n);
    for (int i=0; i<n; i++) {
        int c; cin >> c;
        for (int j=0; j<c; j++) {
            int el; cin >> el;
            slots[i].push_back(el);
        }
    }
    int m;
    cin >> m;
    vector<vector<int>> banned(m, vector<int>(n));
    for (int i=0; i<m; i++) {
        for (int j=0; j<n; j++) cin >> banned[i][j];
    }

    vector<vector<uint64_t>> hashes(slots.size());
    for (int i=0; i<hashes.size(); i++) hashes[i].resize(slots[i].size());
    for (auto &i : hashes) for (auto &j : i) j = rng();\

    struct PQEntry {
        int val; uint64_t hash;
        vector<int> indices;
        bool operator<(const PQEntry &other) const {
            return val < other.val;
        }
    };

    unordered_set<uint64_t> banned_hashes;

    for (auto &i : banned) {
        uint64_t hsh = 0;
        for (int j=0; j<i.size(); j++) hsh ^= hashes[j][i[j]-1];
        banned_hashes.insert(hsh);
    }

    unordered_set<uint64_t> seen_hashes;
    vector<int> starting_vector;
    for (auto &i : slots) starting_vector.push_back(i.size()-1);

    priority_queue<PQEntry> pq;
    int starting_val = 0; uint64_t starting_hash = 0;
    for (auto &i : slots) {
        starting_val += i.back();
    }
    for (auto &i : hashes) {
        starting_hash ^= i.back();
    }
    PQEntry starting_entry{starting_val, starting_hash, starting_vector};
    pq.push(starting_entry);
    seen_hashes.insert(starting_hash);
    while (1) {
        auto cur_entry = pq.top(); pq.pop();
        if (!banned_hashes.count(cur_entry.hash)) {
            for (auto &i : cur_entry.indices) {
                cout << i+1 << ' ';
            }
            return;
        }
        for (int i=0; i<cur_entry.indices.size(); i++) {
            if (cur_entry.indices[i] == 0) continue;
            uint64_t new_hash = cur_entry.hash;
            int new_val = cur_entry.val;
            new_hash ^= hashes[i][cur_entry.indices[i]];
            new_val -= slots[i][cur_entry.indices[i]];
            new_hash ^= hashes[i][cur_entry.indices[i]-1];
            new_val += slots[i][cur_entry.indices[i]-1];
            if (seen_hashes.count(new_hash)) continue;
            seen_hashes.insert(new_hash);
            auto new_indices = cur_entry.indices;
            new_indices[i]--;
            PQEntry new_entry{new_val, new_hash, new_indices};
            pq.push(new_entry);
        }
    }

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    //cin >> t;
    while (t--) solve();

    return 0;
}
