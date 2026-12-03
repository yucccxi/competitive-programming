#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

void solve() {
    int n, k, p;
    cin >> n >> k >> p;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    sort(a.begin(), a.end());

    vector<ll> pref(n + 1);
    for (int i = 1; i <= n; i++) {
        pref[i] = pref[i - 1] + a[i];
    }

    ll ans = 0;

    int i;
    for (i = k; i <= n; i += k) {
        ll val = pref[i] - pref[i - k];
        if (val <= p) {
            ans += p;
        } else break;
    }

    for (int j = i - k + 1; j <= n; j++) {
        ans += a[j];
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