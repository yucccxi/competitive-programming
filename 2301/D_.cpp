#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const ll INF = 9e18;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1), b(m + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    for (int i = 1; i <= m; i++) {
        cin >> b[i];
    }

    sort(a.begin() + 1, a.end(), [&](const int i, const int j) -> bool {
        return i > j;
    });

    sort(b.begin() + 1, b.end(), [&](const int i, const int j) -> bool {
        return i > j;
    });

    vector<ll> pa(n + 1), pb(m + 1);
    for (int i = 1; i <= n; i++) {
        pa[i] = pa[i - 1] + a[i];
    }

    for (int i = 1; i <= m; i++) {
        pb[i] = pb[i - 1] + b[i];
    }

    vector<ll> sma(n + 2, -INF), smb(m + 2, -INF);
    for (int i = n; i >= 1; i--) {
        sma[i] = max(sma[i + 1], (ll)a[i]);
    }

    for (int i = m; i >= 1; i--) {
        smb[i] = max(smb[i + 1], (ll)b[i]);
    }

    int mnlen = min(n, m);

    ll ans = -INF;

    for (int i = 1; i <= mnlen; i++) {
        ans = max(ans, (pa[i] + pb[i - 1]) * 2 + smb[i]);
        ans = max(ans, (pa[i - 1] + pb[i]) * 2 + sma[i]);
        if (i + 1 <= n) ans = max(ans, (pa[i] + pb[i]) * 2 + sma[i + 1]);
        if (i + 1 <= m) ans = max(ans, (pa[i] + pb[i]) * 2 + smb[i + 1]);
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