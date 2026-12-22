// O(n^2) reference: dp[i] = best profit when i is the chosen rectangle with the largest x.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Rect { ll x, y, a; };

int main() {
    int n;
    cin >> n;
    vector<Rect> r(n);
    for (auto& e : r) cin >> e.x >> e.y >> e.a;
    sort(r.begin(), r.end(), [](const Rect& a, const Rect& b) { return a.x < b.x; });

    vector<ll> dp(n);
    ll best = 0;  // the empty subset is allowed
    for (int i = 0; i < n; i++) {
        ll add = 0;
        for (int j = 0; j < i; j++) add = max(add, dp[j] - r[j].x * r[i].y);
        dp[i] = r[i].x * r[i].y - r[i].a + add;
        best = max(best, dp[i]);
    }
    cout << best << "\n";
}
