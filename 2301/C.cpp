#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int ans = 1 << 20, cur = 0;

    auto dfs = [&](auto &&self, int bit, vector<int> vec) -> void {
        if (bit < 0) {
            ans = min(ans, cur);
            return;
        }

        vector<int> b0, b1;
        for (int x : vec) {
            if (x >> bit & 1) b1.push_back(x);
            else              b0.push_back(x);
        }

        int z = b0.size();
        int o = b1.size();

        if (z >= k && o >= k) {
            self(self, bit - 1, b0);
            self(self, bit - 1, b1);
        } else if (z >= k) {
            self(self, bit - 1, b0);
        } else if (o >= k) {
            self(self, bit - 1, b1);
        } else {
            cur += (1 << bit);
            self(self, bit - 1, vec);
            cur -= (1 << bit);
        }
    };

    dfs(dfs, 19, a);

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