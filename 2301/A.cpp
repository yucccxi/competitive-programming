#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

void solve() {
    int n; cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    int ans = 0;
    for (int i = n; i >= 1; i--) {
        bool ok = false;
        for (int j = 1; j <= i && !ok; j++) {
            for (int k = j; k <= i && !ok; k++) {
                if (a[j] + a[k] == a[i]) {
                    ok = true;
                    break;
                }
            }
        }

        ans += ok;
    }

    cout << ans << endl;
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