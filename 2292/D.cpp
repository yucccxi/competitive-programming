#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

void solve() {
    int n; cin >> n;
    vector<int> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    for (int i = 1; i <= n; i++) {
        cin >> b[i];
    }

    vector<ll> suffa(n + 2), suffb(n + 2);
    for (int i = n; i >= 1; i--) {
        suffa[i] = suffa[i + 1] + a[i];
        suffb[i] = suffb[i + 1] + b[i];
    }

    for (int i = 1; i <= n; i++) {
        if (i & 1) {
            if (suffa[i] > suffb[i]) {
                cout << "Sunny" << endl;
                return;
            } else if (suffa[i] < suffb[i]) {
                cout << "Aubrey" << endl;
                return;
            }
        } else {
            if (suffa[i] > suffb[i]) {
                cout << "Aubrey" << endl;
                return;
            } else if (suffa[i] < suffb[i]) {
                cout << "Sunny" << endl;
                return;
            }
        }
    }

    cout << "Draw" << endl;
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