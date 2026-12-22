// E. The Fair Nut and Rectangles
// https://codeforces.com/problemset/problem/1083/E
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
    vector<pair<int, int>> points(n);
    for (int i=0; i<n; i++) cin >> points[i].first >> points[i].second;
    struct Point {
        int x, y;
        bool operator<(const Point &other) const {
            auto t1 = y/x, t2 = other.y/other.x;
            return t1==t2 ? (double)y/x < (double)other.y/other.x : t1<t2;
        }
    };
    set<Point> st;
    for (auto &p : points) st.insert(Point{p.first, p.second});
    ll tot = points.begin()
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    //cin >> t;
    while (t--) solve();

    return 0;
}
