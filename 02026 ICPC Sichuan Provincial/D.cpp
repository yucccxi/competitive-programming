#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

void solve() {
    string s; cin >> s;
    int n = s.size();

    if (n == 1) {
        cout << "YES" << endl;
        return;
    }

    s = '.' + s;

    int f[2][26] = {};

    for (int i = 1; i <= n; i++) {
        f[i & 1][s[i] - 'a']++;
    }

    if (n & 1 ^ 1) {
        bool ok = true;
        for (int i = 0; i < 26; i++) {
            if (f[0][i] != f[1][i]) {
                ok = false;
                break;
            }
        }

        cout << (ok ? "YES" : "NO") << endl;
    } else {
        int cnt[2] = {};
        for (int i = 0; i < 26; i++) {
            cnt[0] += f[0][i] & 1;
            cnt[1] += f[1][i] & 1;
        }

        if (n % 4 == 1) {
            cout << (cnt[0] == 0 && cnt[1] == 1 ? "YES" : "NO") << endl;
        } else {
            cout << (cnt[0] == 1 && cnt[1] == 0 ? "YES" : "NO") << endl;
        }
    }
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