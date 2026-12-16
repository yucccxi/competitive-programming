#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

struct UnionFind {
    int n;
    vector<int> parent, sz;

    UnionFind(int _n) : n(_n) {
        parent.resize(n + 1);
        sz.resize(n + 1, 1);
        for (int i = 1; i <= n; i++) parent[i] = i;
    }
    
    int find(int u) {
        if (u == parent[u]) return u;
        return parent[u] = find(parent[u]);
    }

    bool merge(int u, int v) {
        u = find(u), v = find(v);
        if (u == v) return false;
        if (sz[u] > sz[v]) swap(u, v);
        sz[v] += sz[u];
        parent[u] = v;
        return true;
    }
};

void solve() {
    int n; cin >> n;
    vector<vector<int>> G(n + 1);
    UnionFind uf(n);
    int p, q;
    for (int i = 1; i <= n; i++) {
        int u, v;
        cin >> u >> v;
        if (uf.merge(u, v)) {
            G[u].push_back(v);
            G[v].push_back(u);
        } else p = u, q = v;
    }

    auto path = [&](int u, int v) -> vector<int> {
        vector<int> P;

        vector<int> parent(n + 1);
        auto dfs = [&](auto &&self, int u, int p) -> void {
            parent[u] = p;
            for (int v : G[u]) {
                if (p == v) continue;
                self(self, v, u);
            }
        };

        dfs(dfs, u, 0);

        while (v != 0) {
            P.push_back(v);
            v = parent[v];
        }

        return P;
    };

    vector<int> P = path(p, q);

    vector<bool> marked(n + 1);
    for (int x : P) marked[x] = true;

    auto dfs = [&](auto &&self, int u, int p) -> int {
        int sz = 1;
        for (int v : G[u]) {
            if (p == v || marked[v]) continue;
            sz += self(self, v, u);
        }
        return sz;
    };

    vector<int> all;
    for (int x : P) {
        all.push_back(dfs(dfs, x, 0));
    }

    ll ans = (ll)n * (n - 1) / 2;

    ll seen = 0;
    for (int x : all) {
        ans += seen * x;
        seen += x;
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