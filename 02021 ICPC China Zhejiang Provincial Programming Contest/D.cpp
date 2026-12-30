#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int MAXN = 1e5 + 5;

ll INF;

int n, m, q;
ll dist[MAXN][20];

void solve() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        int lu = 31 - __builtin_clz(u);
        int lv = 31 - __builtin_clz(v);
        int len = lv - lu;
        dist[v][len] = min(dist[v][len], w);
    }

    for (int i = 1; i <= n; i++) {
        dist[i][0] = 0;
    }

    for (int i = n; i >= 1; i--) {
        for (int j = ) {

        }
    }

    cin >> q;
    while (q--) {

    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    memset(dist, 0x3f, sizeof(dist));
    memset(&INF, 0x3f, sizeof(ll));

    int t = 1;
    while (t--) {
        solve();
    }

    return 0;
}