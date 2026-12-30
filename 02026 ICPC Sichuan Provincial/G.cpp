#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    vector<int> alt = a;
    for (int i = 2; i <= n; i += 2) {
        alt[i] *= -1;
    }

    vector<ll> pref(n + 1);
    for (int i = 1; i <= n; i++) {
        pref[i] = pref[i - 1] + alt[i];
    }

    unordered_map<ll, int> mp[2] = {};

    mp[0][0]++;

    ll ans = 0;
    ll delta = k - pref[n];
    for (int i = 1; i <= n; i++) {
        ll back = pref[n] - pref[i];

        {
            ans += mp[i & 1][pref[i] + delta];
        }

        {
            ans += mp[i & 1 ^ 1][pref[i] + 2 * back + delta];
        }

        mp[i & 1][pref[i]]++;
    }

    cout << ans << endl;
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