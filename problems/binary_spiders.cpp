// D. Binary Spiders
// https://codeforces.com/problemset/problem/1625/D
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

int node_ptr = 0;
int k;

struct TrieNode {
    TrieNode *children[2] = {};
    int val;
};

static TrieNode nodes[(int)1e7];

struct Trie {
    TrieNode root;

    void add_value(int v, int idx) {
        TrieNode *cur = &root;
        for (int i=31; i>=0; i--) {
            int child_idx = 1 & (v>>i);
            if (cur->children[child_idx] == nullptr) {
                cur->children[child_idx] = &nodes[node_ptr++];
            }
            cur = cur->children[child_idx];
            cur->val = idx;
        }
    }

    std::optional<int> probe_value(int v, int idx) {
        TrieNode *cur = &root;
        for (int i=31; i>=0; i--) {
            int child_idx = (1 & (v>>i)) ^ (1 & (k>>i));
            if (!((k>>i) & 1) && cur->children[!child_idx]) return cur->children[!child_idx]->val;
            if (cur->children[child_idx] == nullptr) {
                return nullopt;
            }
            cur = cur->children[child_idx];
        }
        if (cur->val != idx) return cur->val;
        return nullopt;
    }
};

void solve() {
    int n;
    cin >> n >> k;
    vector<int> a(n);
    if (k == 0) {
        cout << n << endl;
        for (int i=1; i<=n; i++) cout << i << ' ';
        cout << endl;
        return;
    }
    for (int i=0; i<n; i++) cin >> a[i];

    int bi = 31-__builtin_clz(k);
    
    unordered_map<int, vector<pair<int, int>>> mp;
    for (int i=0; i<n; i++) {
        mp[a[i] >> (bi+1)].push_back({a[i], i});
    }

    vector<int> res;


    for (auto &[key, v] : mp) {
        Trie trie;
        vector<int> to_add;
        for (auto &[val, idx] : v) trie.add_value(val, idx);
        for (auto &[val, idx] : v) {
            auto ret = trie.probe_value(val, idx);
            if (ret != nullopt) {
                to_add = {idx, ret.value_or(-1)};
                break;
            }
        }
        if (!to_add.empty()) {res.push_back(to_add[0]); res.push_back(to_add[1]);}
        else res.push_back(v[0].second);
    }

    if (res.size() <= 1) {
        cout << -1 << endl;
        return;
    }
    cout << res.size() << endl;
    for (auto &i : res) cout << i+1 << ' ';
    cout << endl;
    return;



    
    


}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    //cin >> t;
    while (t--) solve();

    return 0;
}
