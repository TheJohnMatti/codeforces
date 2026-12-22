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

// Exact p/q with exact comparisons (cross-multiplied in __int128, so p and q can be any size
// that fits in long long). Compares with integers too: Fraction(7, 2) >= 3.
struct Fraction {
    long long p, q; // q > 0 always; not reduced
    Fraction(long long _p = 0, long long _q = 1) : p(_p), q(_q) {
        assert(q != 0); // in CHT: two lines with the same slope
        if (q < 0) p = -p, q = -q;
    }

    auto operator<=>(const Fraction& o) const { return (__int128)p * o.q <=> (__int128)o.p * q; }
    bool operator==(const Fraction& o) const { return (__int128)p * o.q == (__int128)o.p * q; }

    // round toward -inf / +inf, correct for negatives (plain p / q rounds toward 0)
    long long floor() const { return p / q - (p % q < 0); }
    long long ceil() const { return p / q + (p % q > 0); }

    friend ostream& operator<<(ostream& os, const Fraction& f) { return os << f.p << "/" << f.q; }
};

struct Rect {
    ll x, y, a;
};

void solve() {
    int n;
    cin >> n;
    vector<Rect> rects(n);
    for (int i=0; i<n; i++) cin >> rects[i].x >> rects[i].y >> rects[i].a;

    sort(rects.begin(), rects.end(), [&](Rect &a, Rect &b){return a.x < b.x;});

    vector<int> stck;
    vector<ll> dp(n);
    int start = 0;

    auto beats = [&](int i, int j) {
        return Fraction(dp[i] - dp[j], rects[i].x - rects[j].x);
    };

    auto extend = [&](int i, int j) -> ll {
        return max(rects[j].x * rects[j].y - rects[j].a, dp[i] + rects[j].x * rects[j].y - rects[j].a - rects[i].x * rects[j].y);
    };

    for (int i=0; i<n; i++) {
        while (stck.size() > start+1 && beats(stck[start+1], stck[start]) >= rects[i].y) start++;
        if (stck.empty()) dp[i] = rects[i].x * rects[i].y - rects[i].a;
        else dp[i] = extend(stck[start], i);
        while (stck.size() > start+1 && 
            beats(stck[stck.size()-1], stck[stck.size()-2]) <= beats(i, stck[stck.size()-2]))
                stck.pop_back();
        stck.push_back(i);
    }
    cout << *max_element(dp.begin(), dp.end()) << endl;

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    //cin >> t;
    while (t--) solve();

    return 0;
}