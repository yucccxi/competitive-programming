#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

void solve() {
    int n; cin >> n;
    ll val[2] = {};
    for (int i = 1; i <= n; i++) {
        int x; cin >> x;
        val[__builtin_popcount(x) & 1] += x;
    }

    cout << max(val[0], val[1]) << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}