#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

void solve() {
    int a, b, c;
    cin >> a >> b >> c;
    if ((a ^ b ^ c) != 0) {
        cout << -1 << endl;
    } else {
        cout << (a | b | c) << endl;
    }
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