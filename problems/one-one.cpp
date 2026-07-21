#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve() {
    int n;
    cin >> n;

    string s;
    cin >> s;

    vector<bool> can_be_set(n);

    can_be_set[0] = s[0] == '1';
    can_be_set[n-1] = s[n-1] == '1';

    for (int i{1}; i<n-1; i++) {
        can_be_set[i] = s[i] == '1' || can_be_set[i-1] && s[i+1] == '1';
    }

    int tot = accumulate(can_be_set.begin(), can_be_set.end(), 0);
    int zeros = 0;
    for (int i{}; i<n; i++) s[i] = can_be_set[i] ? '1' : '0';
    int streak = 0;
    for (int i{0}; i<n; i++) {
        if (s[i] == '0') {
            zeros += (streak-1) / 2;
            zeros++;
            streak=0;
        }
        else streak++;
    }
    zeros += (streak-1) / 2;
    cout << n - zeros << ' ' << tot << endl;
    
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
