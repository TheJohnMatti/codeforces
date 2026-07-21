#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int i=0; i<n; i++) cin >> a[i];
    vector<vector<int>> rem(m);
    for (int i=0; i<n; i++) {
        rem[a[i]%m].push_back(i);
    }
    int target = n / m;
    ll score = 0;
    vector<int> stack;
    auto handle = [&](int i) {
        while (rem[i].size() < target && stack.size()) {
            int idx = stack.back(); stack.pop_back();
            rem[i].push_back(idx);
            int diff = (i - a[idx]%m + m) % m;
            score += diff;
            a[idx] += diff; 
        }
        while (rem[i].size() > target) {
            stack.push_back(rem[i].back()); rem[i].pop_back();
        }
    };

    for (int i=0; i<m; i++) {
        handle(i);
    }

    for (int i=0; i<m; i++) {
        handle(i);
    }
    cout << score << endl;
    for (auto &i : a) {
        cout << i << ' ';
    }
    cout << endl;

    return 0;
}
