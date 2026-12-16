#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    ll sm = 0;
    for (int i = 1; i <= n; i++) {
        sm += a[i];
    }

    ll mod = sm % m;

    ll g = __gcd(n - 1, m);

    if (g == 1) {
        cout << (ll)(m - 1) * n << endl;
        return;
    }

    ll mx = mod + (m - mod - 1) / g * g;

    ll ans = mx * n;
    ll need = m - 1 - mx;
    ans += need * (n - 1);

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