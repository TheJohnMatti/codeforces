#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve() {
    int x, cnt=0;
    cin >> x;
    for (int i=x; i<x+100; i++) {
        string s = to_string(i); int sm = 0;
        for (int j=0; j<s.size(); j++) sm += s[j]-'0';
        if (i-sm==x) cnt++;
    }
    cout << cnt << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
