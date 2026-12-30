#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const ll INF = 9e18;

void solve() {
    int n, m;
    cin >> n >> m;
    int mx = 0;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        mx = max(mx, a[i]);
    }

    vector<vector<int>> G(n + 1);
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<ll> t(n + 1, INF), dist(n + 1, INF);
    queue<int> q;
    for (int u = 1; u <= n; u++) {
        if (a[u] == mx) {
            q.push(u);
            dist[u] = 0;
            t[u] = 0;
        }
    }

    while (q.size() > 0) {
        int u = q.front();
        q.pop();

        for (int v : G[u]) {
            if (dist[v] > dist[u] + 1) continue;

            dist[v] = dist[u] + 1;
            
            int delta = mx - a[v];
            int nt = dist[v] + delta - 1;
            
            if (t[v] > nt) {
                t[v] = nt;
                q.push(v);
            }
        }
    }

    ll ans = 0;
    for (int u = 1; u <= n; u++) {
        ans = max(ans, t[u]);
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