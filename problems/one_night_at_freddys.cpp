#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve() {

    int n, m, l;
    cin >> n >> m >> l;

    vector<int> a(n);
    for (int i{}; i < n; i++) cin >> a[i];

    int in_consideration = min(n+1, m);

    multiset<int> top;
    for (int i{}; i < in_consideration; i++) top.insert(0);

    int ptr2 = 0; 
    for (int i{1}; i <= l; i++) {
        int nv = *top.begin()+1;
        top.erase(top.begin());
        top.insert(nv);
        if (ptr2 < a.size() && a[ptr2] == i) {
            ptr2++;
            int remaining = a.size() - ptr2;
            in_consideration = min(remaining+1, m);
            top.erase(prev(top.end()));
            if (in_consideration >= m) {
                top.insert(0);
            }
        }
    }

    cout << *top.rbegin() << endl;

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
