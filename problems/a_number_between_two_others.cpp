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
        ll x, y;
        cin >> x >> y;

        for (ll i=2*x; i<y; i+=x) {
            if (y%i) {
                cout << "YES" << endl;
                goto end;
            }
        }

        cout << "NO" << endl;

        end:
        int dum;
    }

    return 0;
}
