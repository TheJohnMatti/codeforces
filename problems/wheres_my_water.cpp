#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve() {
    int n, h;
    cin >> n >> h;

    vector<int> a(n);
    for (int i{}; i<n; i++) cin >> a[i];


    vector<ll> drain(n);

    for (int i=0; i<n; i++) {
        drain[i] = h-a[i];
        int mx = a[i];
        for (int j=i+1; j<n; j++) {
            mx = max(mx, a[j]);
            drain[i] += h-mx;
        }
        mx = a[i];
        for (int j=i-1; j>=0; j--) {
            mx = max(mx, a[j]);
            drain[i] += h-mx;
        }
    }
    ll res = 0;

    for (int i=0; i<n; i++) {
        int rmq = a[i], rmq_i = i;
        for (int j=i; j<n; j++) {
            if (a[j] > rmq) {
                rmq = a[j];
                rmq_i = j;
            }
            res = max(res, drain[i] + drain[j] - drain[rmq_i]);
        }
    }
    cout << res << endl;

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
