#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int INF = 2e9;

map<int, int> sieve(int x) {
    map<int, int> mp;
    for (int i = 2; i * i <= x; i++) {
        if (x % i == 0) {
            while (x % i == 0) {
                x /= i;
                ++mp[i];
            }
        }
    }

    if (x > 1) ++mp[x];

    return mp;
}

void solve() {
    int a, b;
    cin >> a >> b;
    if (a == b) {
        cout << -1 << endl;
        return;
    } 

    map<int, int> mpa = sieve(a);
    map<int, int> mpb = sieve(b);

    int ans = INF;

    for (auto &[k, v] : mpa) {
        int v2 = mpb[k];
        if (v != v2) {
            int val = 1;
            for (int i = 0; i < min(v, v2) + 1; i++) {
                val *= k;
            }
            ans = min(ans, val);
        }
    }

    for (auto &[k, v] : mpb) {
        int v2 = mpa[k];
        if (v != v2) {
            int val = 1;
            for (int i = 0; i < min(v, v2) + 1; i++) {
                val *= k;
            }
            ans = min(ans, val);
        }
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