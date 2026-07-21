#include <bits/stdc++.h>
#define all(v) (v).begin(), (v).end()
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {

        int n, k, p, q;
        cin >> n >> k >> p >> q;
        vector<int> a(n);
        for (int i=0; i<n; i++) cin >> a[i];
        vector<int> b(n), c(n);
        for (int i=0; i<n; i++) {
            b[i] = min(a[i] % p % q, a[i] % q % p);
            c[i] = a[i] % p % q;
        }
        vector<ll> pre_1(n), pre_2(n), pre(n);
        for (int i=0; i<n; i++) {
            pre_1[i] = a[i] % p % q + (i ? pre_1[i-1] : 0);
            pre_2[i] = a[i] % q % p + (i ? pre_2[i-1] : 0);
            pre[i] = b[i] + (i ? pre[i-1] : 0);
        }

        auto rest_except = [&](int l, int r) {
            return (l ? pre[l-1] : 0) + pre[n-1] - pre[r];
        };

        ll res = LLONG_MAX;
        for (int i=k-1; i<n; i++) {
            ll opt_first = min(pre_1[i]-(i>=k?pre_1[i-k]:0), pre_2[i]-(i>=k?pre_2[i-k]:0));
            res = min(res, opt_first + rest_except(i-k+1, i));
        }
        cout << res << endl;

    }

    return 0;
}
