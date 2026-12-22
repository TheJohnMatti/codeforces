#pragma once
#include <bits/stdc++.h>
using namespace std;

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
