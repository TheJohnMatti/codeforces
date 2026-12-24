#pragma once
#include <bits/stdc++.h>
using namespace std;

// Exact p/q. Mixes with integers: Fraction(7, 2) >= 3, 1 - f, f *= 2.
// Building and comparing never call gcd, so it stays cheap for CHT. + - * / reduce the result,
// and assert (rather than silently overflow) if it still doesn't fit in long long.
struct Fraction {
    long long p, q; // q > 0 always; only reduced after arithmetic
    Fraction(long long _p = 0, long long _q = 1) : p(_p), q(_q) {
        assert(q != 0); // in CHT: two lines with the same slope
        if (q < 0) p = -p, q = -q;
    }

    static Fraction reduced(__int128 p, __int128 q) {
        assert(q != 0);
        __int128 a = p < 0 ? -p : p, b = q < 0 ? -q : q;
        while (b) { __int128 r = a % b; a = b; b = r; }
        if (q < 0) a = -a;
        p /= a, q /= a;
        assert(-LLONG_MAX <= p && p <= LLONG_MAX && q <= LLONG_MAX);
        return Fraction((long long)p, (long long)q);
    }
    Fraction reduced() const { return reduced(p, q); }

    friend Fraction operator+(const Fraction& a, const Fraction& b) { return reduced((__int128)a.p * b.q + (__int128)b.p * a.q, (__int128)a.q * b.q); }
    friend Fraction operator-(const Fraction& a, const Fraction& b) { return reduced((__int128)a.p * b.q - (__int128)b.p * a.q, (__int128)a.q * b.q); }
    friend Fraction operator*(const Fraction& a, const Fraction& b) { return reduced((__int128)a.p * b.p, (__int128)a.q * b.q); }
    friend Fraction operator/(const Fraction& a, const Fraction& b) { return reduced((__int128)a.p * b.q, (__int128)a.q * b.p); }
    Fraction operator-() const { return Fraction(-p, q); }
    Fraction& operator+=(const Fraction& o) { return *this = *this + o; }
    Fraction& operator-=(const Fraction& o) { return *this = *this - o; }
    Fraction& operator*=(const Fraction& o) { return *this = *this * o; }
    Fraction& operator/=(const Fraction& o) { return *this = *this / o; }

    auto operator<=>(const Fraction& o) const { return (__int128)p * o.q <=> (__int128)o.p * q; }
    bool operator==(const Fraction& o) const { return (__int128)p * o.q == (__int128)o.p * q; }

    // round toward -inf / +inf, correct for negatives (plain p / q rounds toward 0)
    long long floor() const { return p / q - (p % q < 0); }
    long long ceil() const { return p / q + (p % q > 0); }
    friend Fraction abs(const Fraction& f) { return f.p < 0 ? -f : f; }
    explicit operator double() const { return (double)p / q; }

    friend ostream& operator<<(ostream& os, const Fraction& f) { return os << f.p << "/" << f.q; }
};

// p/q with p and q both kept mod M, for "print the answer mod 998244353". Never overflows, and
// / is just a multiplication: the one modular inverse is paid in value().
//   ModFraction<998244353> r = 1;  r += Fraction(1, 3);  cout << r;   // prints r.value()
// No < or >: order means nothing mod M. Every denominator must be coprime to M (automatic if M is
// prime and the denominator isn't a multiple of it).
template<long long M>
struct ModFraction {
    static_assert(1 < M && M < (1LL << 62));
    long long p, q; // both in [0, M)
    ModFraction(long long _p = 0, long long _q = 1) : p(_p % M), q(_q % M) {
        if (p < 0) p += M;
        if (q < 0) q += M;
        assert(q != 0); // dividing by 0 mod M
    }
    ModFraction(const Fraction& f) : ModFraction(f.p, f.q) {}

    static long long mul(long long a, long long b) {
        if constexpr (M <= (1LL << 31)) return a * b % M;
        else return (__int128)a * b % M;
    }

    // p * q^-1 mod M, in [0, M)
    long long value() const {
        long long a = q, b = M, u = 1, v = 0;
        while (b) {
            long long t = a / b;
            a -= t * b, swap(a, b);
            u -= t * v, swap(u, v);
        }
        assert(a == 1); // q has no inverse mod M
        return mul(p, u < 0 ? u + M : u);
    }

    friend ModFraction operator+(const ModFraction& a, const ModFraction& b) { return {mul(a.p, b.q) + mul(b.p, a.q), mul(a.q, b.q)}; }
    friend ModFraction operator-(const ModFraction& a, const ModFraction& b) { return {mul(a.p, b.q) - mul(b.p, a.q), mul(a.q, b.q)}; }
    friend ModFraction operator*(const ModFraction& a, const ModFraction& b) { return {mul(a.p, b.p), mul(a.q, b.q)}; }
    friend ModFraction operator/(const ModFraction& a, const ModFraction& b) { return {mul(a.p, b.q), mul(a.q, b.p)}; }
    ModFraction operator-() const { return {-p, q}; }
    ModFraction& operator+=(const ModFraction& o) { return *this = *this + o; }
    ModFraction& operator-=(const ModFraction& o) { return *this = *this - o; }
    ModFraction& operator*=(const ModFraction& o) { return *this = *this * o; }
    ModFraction& operator/=(const ModFraction& o) { return *this = *this / o; }
    bool operator==(const ModFraction& o) const { return mul(p, o.q) == mul(o.p, q); }

    friend ostream& operator<<(ostream& os, const ModFraction& f) { return os << f.value(); }
};
