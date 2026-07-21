#include <bits/stdc++.h>
#define all(v) (v).begin(), (v).end()
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int l;
        for (int i=0; i<n; i++) cin >> l;
        if (n == 1) {
            cout << 1 << endl;
        } else {
            for (int i=0; i<n; i++) {
                cout << 2 << ' ';
            }
            cout << endl;
        }
    }

    return 0;
}
