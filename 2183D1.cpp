#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int INF = 1e9;

void solve() {
    int n; cin >> n;
    vector<vector<int>> G(n + 1);
    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<int> dist(n + 1, INF);
    vector<int> cnt(n + 1);

    queue<int> q;
    dist[1] = 0;
    q.push(1);
    cnt[0]++;

    while (q.size() > 0) {
        int u = q.front();
        q.pop();
        for (int v : G[u]) {
            if (dist[v] != INF) continue;
            dist[v] = dist[u] + 1;
            cnt[dist[v]]++;
            q.push(v);
        }
    }

    int ans = *max_element(cnt.begin(), cnt.end());
    for (int i = 1; i <= n; i++) {
        if () {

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