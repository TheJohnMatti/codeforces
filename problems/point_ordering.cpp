// C. Point Ordering
// https://codeforces.com/problemset/problem/1254/C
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

    vector<int> top, bottom, tl, tr, bl, br;
    int top_max{-1}, bottom_max{-1};
    for (int i=3; i<=n; i++) {
        cout << 2 << ' ' << 1 << ' ' << 2 << ' ' << i << endl;
        cout.flush();
        int dir;
        cin >> dir;
        if (dir == 1) top.push_back(i);
        else bottom.push_back(i);
    }
    vector<ll> triangle(n+1);
    if (top.size()) {
        ll mx{0}, max_idx{-1};
        for (auto &i : top) {
            cout << 1 << ' ' << 1 << ' ' << 2 << ' ' << i << endl;
            cout.flush();
            cin >> triangle[i];
            if (triangle[i] > mx) {
                mx = triangle[i];
                top_max = max_idx = i;
            }
        }
        for (auto &i : top) {
            if (i == max_idx) continue;
            cout << 2 << ' ' << 1 << ' ' << max_idx << ' ' << i << endl;
            cout.flush();
            int dir;
            cin >> dir;
            if (dir == 1) tl.push_back(i);
            else tr.push_back(i);
        }
        sort(tl.begin(), tl.end(), [&](int a, int b){ return triangle[a] > triangle[b]; });
        sort(tr.begin(), tr.end(), [&](int a, int b){ return triangle[a] < triangle[b]; });
    }
    if (bottom.size()) {
        ll mx{0}, max_idx{-1};
        for (auto &i : bottom) {
            cout << 1 << ' ' << 1 << ' ' << 2 << ' ' << i << endl;
            cout.flush();
            cin >> triangle[i];
            if (triangle[i] > mx) {
                mx = triangle[i];
                bottom_max = max_idx = i;
            }
        }
        for (auto &i : bottom) {
            if (i == max_idx) continue;
            cout << 2 << ' ' << 1 << ' ' << max_idx << ' ' << i << endl;
            cout.flush();
            int dir;
            cin >> dir;
            if (dir == 1) br.push_back(i);
            else bl.push_back(i);
        }
        sort(br.begin(), br.end(), [&](int a, int b){ return triangle[a] > triangle[b]; });
        sort(bl.begin(), bl.end(), [&](int a, int b){ return triangle[a] < triangle[b]; });
    }
    cout << 0 << ' ' << 1 << ' ';
    for (auto &i : bl) cout << i << ' ';
    if (bottom_max != -1) cout << bottom_max << ' ';
    for (auto &i : br) cout << i << ' ';
    cout << 2 << ' ';
    for (auto &i : tr) cout << i << ' ';
    if (top_max != -1) cout << top_max << ' ';
    for (auto &i : tl) cout << i << ' ';

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    //cin >> t;
    while (t--) solve();

    return 0;
}
