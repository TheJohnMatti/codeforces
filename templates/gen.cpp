// Random test generator for `cf stress`. Called as: ./gen <seed>
// Print ONE complete input to stdout. Keep tests tiny (n <= 10): small cases find bugs
// fastest and are easy to read when they fail.
#include <bits/stdc++.h>
using namespace std;

mt19937_64 rng;
long long rnd(long long l, long long r) { return uniform_int_distribution<long long>(l, r)(rng); }

int main(int argc, char** argv) {
    rng.seed(argc > 1 ? atoll(argv[1]) : 0);

    int t = 1;
    cout << t << "\n";
    while (t--) {
        int n = rnd(1, 8);
        cout << n << "\n";
        for (int i = 0; i < n; i++) cout << rnd(1, 10) << " \n"[i == n - 1];
    }
}
