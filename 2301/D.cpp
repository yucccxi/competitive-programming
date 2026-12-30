#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

ll calc(multiset<int> sta, multiset<int> stb) {
    bool turn = true;
    ll pre = 0, ans = 0;
    while (true) {
        if (turn) {
            if (sta.size() == 0) break;
            auto it = --sta.end();
            ll d = pre + *it;
            ans += d;
            pre = d;
            sta.erase(it);
        } else {
            if (stb.size() == 0) break;
            auto it = --stb.end();
            ll d = pre + *it;
            ans += d;
            pre = d;
            stb.erase(it);
        }

        turn = !turn;
    }

    while (sta.size() > 0) {
        ll cur = *sta.begin();
        ans += cur - pre;
        pre = cur;
        sta.erase(sta.begin());
    }

    while (stb.size() > 0) {
        ll cur = *stb.begin();
        ans += cur - pre;
        pre = cur;
        stb.erase(stb.begin());
    }

    return ans;
}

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

    multiset<int> sta, stb;
    for (int i = 1; i <= n; i++) {
        sta.insert(a[i]);
    }

    for (int i = 1; i <= m; i++) {
        stb.insert(b[i]);
    }

    cout << max(calc(sta, stb), calc(stb, sta)) << endl;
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