// E. Prefix Function Queries
// https://codeforces.com/problemset/problem/1721/E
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
    string s;
    cin >> s;
    int q;
    cin >> q;
    vector<string> queries(q);
    for (int i=0; i<q; i++) cin >> queries[i];
    if (s.size() < 10) {
        for (auto &query : queries) {
            auto temp = s + query;
            int res = 0;
            while (res <= temp.size()-1-res && temp[res] == temp[temp.size()-1-res]) res++;
            cout << res << endl;
        }
    } else {
        vector<int> extra(11);
        for (int i=1; i<=10; i++) {
            int res = 0;
            while (i+res <= s.size()-1-res && s[i+res] < s[s.size()-1-res]) res++;
            extra[i] = res;
        }
        for (auto &query : queries) {
            int res = 0;
            while (res < query.size() && s[res] == query[query.size()-1-res]) res++;
            if (res == query.size()) res += extra[query.size()];
            cout << res << endl;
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
