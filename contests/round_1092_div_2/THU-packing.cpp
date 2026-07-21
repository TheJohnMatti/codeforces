#include <bits/stdc++.h>
#define all(v) (v).begin(), (v).end()
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int tst;
    cin >> tst;
    while (tst--) {
        ll t, h, u;
        cin >> t >> h >> u;
        // tu -> 4
        // tt -> 5
        // th -> 5
        // uh/hu -> 6
        ll n = 0;
        ll tu = min(t, u);
        u -= tu; t -= tu;
        n += 4 * tu;
        ll th = min(t/2, h);
        t -= 2*th; h -= th;
        n += 7 * th;
        n += 3 * h;
        n += 3 * u;
        if (t == 1 && h) n += 2;
        else if (t > 0) n += t*2+1;
        cout << n << endl;
    }

    return 0;
}
