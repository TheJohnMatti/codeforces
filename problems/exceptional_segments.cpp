#include <bits/stdc++.h>
#define all(v) (v).begin(), (v).end()
using namespace std;
using ll = long long;

const int mod = 998244353;

void solve() {
    ll n, x;
    cin >> n >> x;
    ll pre_1 = (x+2)/4, post_1=(n+3)/4-pre_1;
    ll pre_3 = x/4+1, post_3=(n+1)/4+1-pre_3;
    ll res = ((pre_1 % mod) * (post_1 % mod) % mod + (pre_3 % mod) * (post_3 % mod) % mod) % mod;
    cout << res << endl;
    return;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
