#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve() {
    int n;
    cin >> n;

    vector<int> a(n), p(n);

    for (int i=0; i<n; i++) cin >> p[i];
    for (int i=0; i<n; i++) cin >> a[i];
    int ptr = 0;
    for (int i=0; i<n; i++) {
        while (ptr < n && p[ptr] != a[i]) ptr++;
        if (ptr==n) { 
            cout << "NO" << endl;
            return; 
        }
    }
    cout << "YES" << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
