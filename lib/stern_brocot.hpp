#pragma once
#include <bits/stdc++.h>
using namespace std;

// Every positive reduced fraction appears exactly once in this tree. A node is the mediant
// (a+c)/(b+d) of its bounds a/b < node < c/d; the root 1/1 has bounds 0/1 and 1/0 (infinity).
// Fractions are pairs {p, q}. All inputs must be >= 0 and bounds at most ~1e18.
struct SternBrocot {
    using ll = long long;
    using frac = pair<ll, ll>;

    // Binary search on fractions with p <= P, q <= Q. pred(p, q) must go false -> true as p/q
    // grows, and be false at 0/1. Returns {largest false, smallest true}, both exact and reduced.
    // If nothing is true, the second is {1, 0}. Calls pred O(log) times.
    template<class F>
    static pair<frac, frac> search(ll P, ll Q, F pred) {
        frac lo{0, 1}, hi{1, 0};
        // x += k*y for the largest k that stays in bounds and keeps pred(x) == side
        auto walk = [&](frac& x, const frac& y, bool side) {
            ll mx = LLONG_MAX, k = 0, s = 1;
            if (y.first) mx = min(mx, (P - x.first) / y.first);
            if (y.second) mx = min(mx, (Q - x.second) / y.second);
            auto ok = [&](ll t) { return t <= mx && pred(x.first + t * y.first, x.second + t * y.second) == side; };
            while (ok(k + s)) k += s, s *= 2;
            while (s /= 2) if (ok(k + s)) k += s;
            x.first += k * y.first, x.second += k * y.second;
        };
        while (lo.first + hi.first <= P && lo.second + hi.second <= Q) {
            walk(lo, hi, false);
            walk(hi, lo, true);
        }
        return {lo, hi};
    }

    // Fraction strictly between a/b < c/d with the smallest denominator (and numerator).
    // c/d may be 1/0.
    static frac simplest(ll a, ll b, ll c, ll d) {
        ll f = a / b;
        if ((__int128)(f + 1) * d < c) return {f + 1, 1};
        auto [p, q] = simplest(d, c - f * d, b, a - f * b);
        return {f * p + q, p};
    }

    // Moves from the root to p/q, run-length encoded: 7/5 -> R1 L2 R1. LCA = common prefix.
    static vector<pair<char, ll>> path(ll p, ll q) {
        vector<pair<char, ll>> r;
        while (p != q) {
            if (p > q) { ll k = (p - 1) / q; r.push_back({'R', k}); p -= k * q; }
            else { ll k = (q - 1) / p; r.push_back({'L', k}); q -= k * p; }
        }
        return r;
    }

    // Inverse of path.
    static frac node(const vector<pair<char, ll>>& path) {
        frac lo{0, 1}, hi{1, 0};
        for (auto [c, k] : path) {
            if (c == 'R') lo.first += k * hi.first, lo.second += k * hi.second;
            else hi.first += k * lo.first, hi.second += k * lo.second;
        }
        return {lo.first + hi.first, lo.second + hi.second};
    }
};
