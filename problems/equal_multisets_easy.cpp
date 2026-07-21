#include <bits/stdc++.h>
#define all(v) (v).begin(), (v).end()
using namespace std;
using ll = long long;

int solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n), b(n);
    for (int i=0; i<n; i++) cin >> a[i];
    for (int i=0; i<n; i++) cin >> b[i];
    int pref = n-k;
    vector<bool> seen(n+1);
    for (int i=0; i<pref; i++) {
        if (b[i] != -1 && a[i] != b[i]) return (cout << "NO" << endl, 0); 
        seen[a[i]] = 1;
    }
    for (int i=n-1; i>=max(n-pref, pref); i--) {
        if (b[i] != -1 && a[i] != b[i]) return (cout << "NO" << endl, 0); 
        seen[a[i]] = 1;
    }
    for (int i=pref; i<n-pref; i++) {
        if (b[i] != -1 && seen[b[i]]) return (cout << "NO" << endl, 0); 
        if (b[i] != -1) seen[b[i]] = 1;
    }
    cout << "YES" << endl;
    return 0;
        
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) solve();
    

    return 0;
}
