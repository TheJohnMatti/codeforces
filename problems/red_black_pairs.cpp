#include <bits/stdc++.h>
#define all(v) (v).begin(), (v).end()
using namespace std;
using ll = long long;

void solve() {

    int n;
    cin >> n;
    string s1(n, '0'), s2(n, '0');
    for (int i=0; i<n; i++) cin >> s1[i];
    for (int i=0; i<n; i++) cin >> s2[i];
    vector<int> dp1(n), dp2(n);
    dp1[0] = s1[0] != s2[0];
    dp2[0] = 0;
    for (int i=1; i<n; i++) {
        dp1[i] = min(dp1[i-1] + (s1[i] != s2[i]), dp2[i-1] + (s1[i-1] != s1[i]) + (s2[i-1] != s2[i]));
        dp2[i] = dp1[i-1];
    }

    cout << dp1[n-1] << endl;

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
