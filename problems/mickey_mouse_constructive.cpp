#include <bits/stdc++.h>
#define all(v) (v).begin(), (v).end()
using namespace std;
using ll = long long;


int count_div(int n) {
    int res = 0;
    for (int i=1; i*i<=n; i++) {
        if (n % i == 0) res += i * i == n ? 1 : 2;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        int x, y;
        cin >> x >> y;
        int sm = x - y, els = x + y;
        cout << (sm == 0 ? 1 : count_div(abs(sm))) << endl;;
        for (int i=0; i<x; i++) cout << 1 << ' ';
        for (int i=0; i<y; i++) cout << -1 << ' ';
        cout << endl;
    }

    return 0;
}
