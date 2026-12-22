    // G. Build an Array
    // https://codeforces.com/contest/2114/problem/G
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
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        for (int i=0; i<n; i++) cin >> a[i];
        vector<int> b(n), c(n);
        for (int i=0; i<n; i++) {
            int x = a[i];
            while (x%2 == 0) c[i]++, x/=2;
            b[i] = x;
        }
        long long total = 0;
        for (int i=0; i<n; i++) total += 1<<c[i];
        for (int i=1; i<n-1; i++) {
            if (b[i] == b[i-1] && b[i] == b[i+1] && a[i] < a[i-1] && a[i] < a[i+1]) {
                int tgt = c[i-1] < c[i+1] ? c[i-1] : c[i+1];
                total -= 1<<tgt;
                total += tgt > c[i] ? (1<<(tgt-c[i]-1)) : 0;
                tgt -= c[i]+1;
            }
        }
        cout << (total >= k ? "YES" : "NO") << endl;
    }

    int main() {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);

        int t = 1;
        cin >> t;
        while (t--) solve();

        return 0;
    }
