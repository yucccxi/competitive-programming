#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int MAXN = 1e5 + 5;
const int INF  = 2e9;

int n, m, d;
int a[MAXN];
vector<int> T[MAXN];

int up[MAXN], down[MAXN];

int dfsdown(int u, int p) {
    int dist = (a[u] ? 0 : -INF);
    for (int v : T[u]) {
        if (p == v) continue;
        dist = max(dist, dfsdown(v, u) + 1);
    }

    return down[u] = dist;
}

void dfsup(int u, int p) {
    vector<int> pre(T[u].size() + 1), suf(T[u].size() + 2);
    pre[0] = -INF, suf[T[u].size() + 1] = -INF;

    for (int i = 1; i <= T[u].size(); i++) {
        int v = T[u][i - 1];
        pre[i] = pre[i - 1];
        if (p == v) continue;
        pre[i] = max(pre[i], down[v]);
    }

    for (int i = T[u].size(); i >= 1; i--) {
        int v = T[u][i - 1];
        suf[i] = suf[i + 1];
        if (p == v) continue;
        suf[i] = max(suf[i], down[v]);
    }

    for (int i = 1; i <= T[u].size(); i++) {
        int v = T[u][i - 1];
        if (p == v) continue;
        up[v] = max(up[v], 1 + up[u]);
        up[v] = max(up[v], 2 + max(pre[i - 1], suf[i + 1]));
        if (a[u]) up[v] = max(up[v], 1);
        dfsup(v, u);
    }
}

void solve() {
    cin >> n >> m >> d;
    for (int i = 1; i <= m; i++) {
        int u; cin >> u;
        a[u] = 1;
    }

    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        T[u].push_back(v);
        T[v].push_back(u);
    }

    for (int i = 1; i <= n; i++) {
        up[i] = -INF, down[i] = -INF;
    }

    dfsdown(1, 0);
    dfsup(1, 0);

    int ans = 0;

    for (int i = 1; i <= n; i++) {
        int dist = max(up[i], down[i]);
        if (dist <= d) {
            ++ans;
        }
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