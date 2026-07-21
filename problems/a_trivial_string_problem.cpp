#include <bits/stdc++.h>
#define all(v) (v).begin(), (v).end()
using namespace std;
using ll = long long;

vector<int> prefix_function(string_view s) {
    int n = (int)s.size();
    vector<int> pi(n);
    for (int i = 1; i < n; i++) {
        int j = pi[i-1];
        while (j > 0 && s[i] != s[j])
            j = pi[j-1];
        if (s[i] == s[j])
            j++;
        pi[i] = j;
    }
    return pi;
}

void solve() {
    int n, q;
    cin >> n >> q;
    string s;
    cin >> s;
    auto sv = string_view(s);
    vector<pair<int, int>> queries(q);
    for (int i=0; i<q; i++) cin >> queries[i].first >> queries[i].second;
    for (auto &[l, r] : queries) {
        auto sub = sv.substr(l-1, r-l+1);
        auto lps = prefix_function(sub);
        vector<int> b(r-l+1);
        for (int i=0; i<r-l+1; i++) {
            if (lps[i] == 0) b[i] = 0;  
            else if (lps[lps[i]-1] == 0) b[i] = lps[i];
            else b[i] = b[lps[i]-1];
        }
        vector<int> dp(r-l+1);
        ll res = 0;
        for (int i=0; i<r-l+1; i++) {
            dp[i] = b[i] == 0 ? 1 : dp[i-b[i]] + 1;
            res += dp[i];
        }
        cout << res << endl;
    }
    

}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
