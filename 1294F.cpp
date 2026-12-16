#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int MAXN  = 2e5 + 5;
const int MAXLG = 21;
const int INF   = 2e9;

int n;
vector<int> T[MAXN];

vector<int> findDiam() {
    vector<int> dist(n + 1), parent(n + 1);
    auto dfs0 = [&](auto &&self, int u, int p) -> void {
        dist[u] = dist[p] + 1;
        parent[u] = p;
        for (int v : T[u]) {
            if (v == p) continue;
            self(self, v, u);
        }
    };

    dfs0(dfs0, 1, 0);
    int s = max_element(dist.begin(), dist.end()) - dist.begin();
    
    dfs0(dfs0, s, 0);
    int t = max_element(dist.begin(), dist.end()) - dist.begin();

    vector<int> D;
    while (t != 0) {
        D.push_back(t);
        t = parent[t];
    }

    return D;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        T[u].push_back(v);
        T[v].push_back(u);
    }

    vector<int> D = findDiam();

    vector<int> dist(n + 1, INF);
    queue<int> q;
    for (int u : D) {
        dist[u] = 0;
        q.push(u);
    }

    while (q.size() > 0) {
        int u = q.front();
        q.pop();

        for (int v : T[u]) {
            if (dist[v] != INF) continue;
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }

    int e;
    int d = -1;

    for (int i = 1; i <= n; i++) {
        if (i == D.front() || i == D.back()) {
            continue;
        }

        if (dist[i] > d) {
            d = dist[i];
            e = i;
        }
    }

    cout << d + D.size() - 1 << endl;
    cout << D.front() << " " << D.back() << " " << e << endl;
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