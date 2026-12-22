// Legal 1083E input: x strictly up, y strictly down (no nesting), and 0 <= a_i <= x_i*y_i.
#include <bits/stdc++.h>
using namespace std;
mt19937_64 rng;
long long rnd(long long l, long long r) { return uniform_int_distribution<long long>(l, r)(rng); }
int main(int argc, char** argv) {
    rng.seed(argc > 1 ? atoll(argv[1]) : 0);
    int n = rnd(1, 8);
    long long hi = rnd(n, 40);
    set<long long> xs, ys;
    while ((int)xs.size() < n) xs.insert(rnd(1, hi));
    while ((int)ys.size() < n) ys.insert(rnd(1, hi));
    vector<long long> x(xs.begin(), xs.end()), y(ys.rbegin(), ys.rend());
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << x[i] << " " << y[i] << " " << rnd(0, x[i] * y[i]) << "\n";
}
