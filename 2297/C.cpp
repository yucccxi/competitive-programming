#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

int calc(int val) {
    if (val % 4 == 0) return val;
    if (val % 4 == 1) return 1;
    if (val % 4 == 2) return val + 1;
    return 0;
}

void solve() {
    int n; cin >> n;
    int xr = calc(n - 1);

    if (xr == n) {
        cout << 0 << endl;
        return;
    }

    if (xr == 0) {
        cout << 1 << endl;
        return;
    }

    cout << 2 << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    // int xr = 0;
    // for (int i = 0; i < 5; i++) {
    //     xr ^= i;
    //     cout << xr << " ";
    // }
    // cout << endl;

    // brute();

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}