// E. Placing Rooks
// https://codeforces.com/problemset/problem/1342/E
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

const int MOD = 998244353;

long long modpow(long long a, long long e, long long mod) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

long long fact(long long n, long long mod) {
    long long res = 1;
    for (int i=1; i<=n; i++) res = res * i % mod;
    return res;
}
struct Stirling {

    ll last_mod = 0;
    vector<ll> fact;

    ll nCr(ll n, ll r, ll mod) {
        return fact[n] * modpow(fact[r], mod-2, mod) % mod * modpow(fact[n-r], mod-2, mod) % mod;
    };

    ll stirling(ll n, ll k, ll mod, bool d_bags = false) {
        if (n < k) return 0;
        if (last_mod != mod || max(n,k)+1 > fact.size()) {
            fact.assign(max(n, k)+1, 0);
            last_mod = mod;
            fact[0] = 1;
            for (int i=1; i<fact.size(); i++) fact[i] = i * fact[i-1] % mod;
        }
        ll res = 0;
        for (int i=0; i<k; i++) {
            auto term = nCr(k, i, mod) * modpow(k-i, n, mod) % mod;
            res = (res + (i%2?-term:term) + mod) % mod;
        }
        if (!d_bags) res = res * modpow(fact[k], mod-2, mod) % mod;
        return res;

    }

};


void solve() {
    int n, k;
    cin >> n >> k;
    if (k >= n) {
        cout << 0 << endl;
        return;
    }
    if (k == 0) {
        ll res = 1;
        for (int i=1; i<=n; i++) res = res * i % MOD;
        cout << res << endl;
        return;
    }
    ll cols = n-k;
    Stirling stirling;
    ll res = stirling.stirling(n, cols, MOD, 1);

    res = res * stirling.nCr(n, cols, MOD) % MOD;

    res = res * 2 % MOD;

    cout << res << endl;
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
