#include <bits/stdc++.h>
#define all(v) (v).begin(), (v).end()
using namespace std;
using ll = long long;


void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(k), b(n);
    for (int i=0; i<k; i++) cin >> a[i];
    for (int i=0; i<n; i++) cin >> b[i];
    priority_queue<pair<int ,int>> pq;
    for (int i=0; i<n; i++) {
        if (b[i] != k+1) pq.push({b[i], i});
    } 

    int ops = 0;
    vector<int> o;
    while (!pq.empty()) {
        auto [val, idx] = pq.top(); pq.pop();
        auto inc = k + 1 - val;
        ops += inc;
        for (int i=0; i<inc; i++) o.push_back(idx);
        if (ops > 1000) {
            cout << -1 << endl;
            return;
        }
    }
    cout << ops << endl;
    for (auto &i : o) cout << i+1 << ' ';
    cout << endl;

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
