// E. Compatible Numbers
// https://codeforces.com/contest/165/problem/E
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

    int mx = *max_element(all(a));
    int mask = 1;
    while (mask < mx) mask = 2*mask+1;
    int mask_len = __builtin_popcount(mask);
    vector<int> dp(mask+1, -1);
    for (auto &i : a) dp[i^mask] = i;
    for (int i=0; i<mask_len; i++) {
        for (int j=mask; j>=0; j--) {
            if (dp[j] == -1 && !((j>>i) & 1)) dp[j] = dp[j^(1<<i)];
        }
    }

    for (auto &i : a) cout << dp[i] << ' ';
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    //cin >> t;
    while (t--) solve();

    return 0;
}
