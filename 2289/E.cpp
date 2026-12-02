#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

void solve() {
    int n, d;
    cin >> n >> d;

    vector<pair<int, int>> child(n);
    for (int i = 1; i <= n - 1; i++) {
        cin >> child[i].first >> child[i].second;
    }

    vector<priority_queue<int>> all(2 * n);
    for (int i = 1; i <= n; i++) {
        all[i].push(i);
    }

    vector<int> depth(2 * n);

    auto dfs = [&](auto &&self, int u, int p) -> void {
        depth[u] = depth[p] + 1;
        if (u <= n) return;
        self(self, child[u - n].first , u);
        self(self, child[u - n].second, u);
    }; dfs(dfs, 2 * n - 1, 0);

    vector<int> ex(n + 1, 2 * n - 1);

    for (int i = n + 1; i <= 2 * n - 1; i++) {
        auto &[u, v] = child[i - n];

        if (all[u].size() == 0) { swap(all[u], all[i]); continue; }
        if (all[v].size() == 0) { swap(all[v], all[i]); continue; }

        if (all[u].top() > all[v].top()) {
            while (all[u].size() > 0 && all[u].top() >= all[v].top() + d) {
                ex[all[u].top()] = i;
                all[u].pop();
            }
        } else {
            while (all[v].size() > 0 && all[v].top() >= all[u].top() + d) {
                ex[all[v].top()] = i;
                all[v].pop();
            }
        }

        if (all[u].size() < all[v].size()) {
            swap(all[i], all[v]);
            while (all[u].size() > 0) {
                all[i].push(all[u].top());
                all[u].pop();
            }
        } else {
            swap(all[i], all[u]);
            while (all[v].size() > 0) {
                all[i].push(all[v].top());
                all[v].pop();
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << depth[i] - depth[ex[i]] << " ";
    }
    cout << endl;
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