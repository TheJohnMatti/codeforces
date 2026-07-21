#include <bits/stdc++.h>
#define all(v) (v).begin(), (v).end()
using namespace std;
using ll = long long;


void solve() {
    string s;
    cin >> s;
    int n = s.size(), i=0;
    for (; i<n-1; i++) if (s[i] == s[i+1]) break;
    if (i == n-1) {
        cout << "YES" << endl;
        return;
    }
    int j = n-1;
    for (; j>0; j--) if (s[j] == s[j-1]) break;
    char pre_bad = s[i], post_bad = s[j+1];
    for (int k=i+1; k<j-1; k++) {
        if (s[k] == s[k+1]) {
            cout << "NO" << endl;
            return;
        }
    }
    int in_between = i-j-1;
    if (in_between == 0) {
        cout << "YES" << endl;
        return;
    }
    if ((in_between % 2) ^ (pre_bad != post_bad)) {
        cout << "YES" << endl;
        return;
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
