#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int MAXN = 1e5 + 5;

int n, m, k;
set<int> st[MAXN];
int a[MAXN];

void solve() {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++) {
        int len; cin >> len;
        while (len--) {
            int x; cin >> x;
            st[i].insert(x);
        }
    }

    for (int i = 1; i <= m; i++) {
        cin >> a[i];
    }

    int pos = 1, ans = 0;
    while (pos <= m) {
        int tpos = pos;
        ++pos;
        for (int me : st[a[tpos]]) {
            int npos = tpos;
            while (npos <= m) {
                if (st[a[npos]].find(me) != st[a[npos]].end()) { // 我克他
                    ++npos;
                } else if (st[me].find(a[npos]) != st[me].end()) { // 他克我
                    break;
                } else {
                    ++npos;
                    break;
                }
            }
            pos = max(pos, npos);
            assert(pos > tpos);
        }
        ++ans;
    }

    cout << ans << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    while (t--) {
        solve();
    }

    return 0;
}