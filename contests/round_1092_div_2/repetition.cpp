#include <bits/stdc++.h>
#define all(v) (v).begin(), (v).end()
using namespace std;
using ll = long long;
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2")

int factors[50]={};

void solve() {
    ll n;
    cin >> n;
    if (n == 1 || n == 2) {
        cout << 0 << endl;
        return;
    }
    ll res = 0;
    ll sqrt_n = sqrt(n);
    for (ll j = 2; j <= sqrt_n; j++) {

        if (n % j == 0) {
            ll b = n / j - 1;
            if (b > sqrt_n && j < b) {
                res++;
            }
        }

        if (n % j != (n / j) % j) continue;
        ll num = n, first_val = -1, cnt = 0, p_val = -1, cur_streak = 1, min_streak = -1;
        while (num) {
            cnt++;
            ll val = num % j;
            if (first_val != -1) {
                if (val != p_val) {
                    min_streak = min_streak == -1 ? cur_streak : gcd(min_streak, cur_streak);
                    cur_streak = 1;
                } else cur_streak++;
                p_val = val;
            }
            else {
                p_val = first_val = val;
            }
            num /= j;
        }
        res += factors[min_streak == -1 ? cur_streak : gcd(cur_streak, min_streak)];
    }
    cout << res+1 << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);


    for (int i=2; i<50; i++) for (int j=2; j<=i; j++) if (i%j==0) factors[i]++;

    int t;
    cin >> t;
    while (t--) solve();
    

    return 0;
}
