#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

ll calc(const vector<int>& b) {
    ll ans = 0;
    int mx = 0;
    for (int v : b) {
        mx = max(mx, v);
        ans += mx;
    }
    return ans;
}

void solve() {
    int n, x;
    cin >> n >> x;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    for (int i = 1; i <= n; i++) {
        ll best = 0;
        for (int p = 0; p <= i; p++) {
            vector<int> b;
            for (int j = 1; j <= p; j++) b.push_back(a[j]);
            b.push_back(x);
            for (int j = p + 1; j <= i; j++) b.push_back(a[j]);
            best = max(best, calc(b));
        }
        cout << best << " ";
    }
    cout << endl;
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