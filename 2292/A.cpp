#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

void solve() {
    int l, a, b;
    cin >> l >> a >> b;

    int g1 = gcd(a, l);
    int g2 = gcd(b, l);
    int L = g1 / gcd(g1, g2) * g2;

    cout << l / L << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}