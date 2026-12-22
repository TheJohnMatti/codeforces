// D. 01 Tree
// https://codeforces.com/problemset/problem/1919/D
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

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i=0; i<n; i++) cin >> a[i];

    // Undo the tree from the bottom: two sibling leaves are adjacent with values v, v+1,
    // and merging them leaves their parent, value v. So the move is "delete x when a
    // current neighbor is x-1". Always delete a largest deletable element.
    vector<int> L(n), R(n);  // doubly linked list by index; -1 / n = no neighbor
    for (int i=0; i<n; i++) L[i] = i-1, R[i] = i+1;

    auto ready = [&](int i) {
        return (L[i] >= 0 && a[L[i]] == a[i]-1) || (R[i] < n && a[R[i]] == a[i]-1);
    };
    vector<bool> queued(n, false);
    priority_queue<pair<int, int>> pq;  // (value, index), largest first
    auto try_push = [&](int i) {
        if (i >= 0 && i < n && !queued[i] && ready(i)) {
            queued[i] = true;
            pq.push({a[i], i});
        }
    };
    for (int i=0; i<n; i++) try_push(i);

    int deleted = 0;
    while (!pq.empty()) {
        int i = pq.top().second;
        pq.pop();
        int l = L[i], r = R[i];  // unlink i; l and r become neighbors
        if (l >= 0) R[l] = r;
        if (r < n) L[r] = l;
        deleted++;
        try_push(l);  // only these two had their neighbors change
        try_push(r);
    }

    // A minimum is never deletable, so the survivor is a minimum: it must be the only 0.
    cout << (deleted == n-1 && *min_element(all(a)) == 0 ? "YES" : "NO") << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}