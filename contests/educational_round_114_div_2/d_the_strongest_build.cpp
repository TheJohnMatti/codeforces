// D. The Strongest Build
// https://codeforces.com/contest/1574/problem/D
#include <bits/stdc++.h>
using namespace std;

#ifdef LOCAL
#include "debug.h"
#else
#define dbg(...)
#define dbgarr(...)
#endif

#define all(v) (v).begin(), (v).end()
using ll = long long;

void solve() {
    int n;
    cin >> n;
    vector<vector<int>> slots(n);
    for (int i=0; i<n; i++) {
        int c; cin >> c;
        for (int j=0; j<c; j++) {
            int el; cin >> el;
            slots[i].push_back(el);
        }
    }
    int m;
    cin >> m;
    vector<vector<int>> banned(m, vector<int>(n));
    for (int i=0; i<m; i++) {
        for (int j=0; j<n; j++) cin >> banned[i][j];
    }
    
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    //cin >> t;
    while (t--) solve();

    return 0;
}
