#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int MAXN = 2e5 + 5;

int n;
ll a[MAXN], b[MAXN];

vector<int> G[MAXN], roots;
vector<int> post;

void dfs(int u, int p) {
    for (int v : G[u]) {
        if (p == v) continue;
        dfs(v, u);
    }
    post.push_back(u);
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    for (int i = 1; i <= n; i++) {
        if (b[i] != -1) {
            G[b[i]].push_back(i);
            G[i].push_back(b[i]);
        } else roots.push_back(i);
    }

    for (int u : roots) dfs(u, 0);

    assert(post.size() == n);

    vector<bool> marked(n + 1);

    ll ans = 0;
    vector<int> all;
    for (int i = 0; i < n; i++) {
        int u = post[i];
        if (a[u] < 0) continue;
        marked[i] = true;
        ans += a[u];
        if (b[u] != -1) {
            a[b[u]] += a[u];
        }

        all.push_back(u);
    }

    for (int i = n - 1; i >= 0; i--) {
        if (marked[i]) continue;

        int u = post[i];

        ans += a[u];
        all.push_back(u);

        marked[i] = true;
    }

    cout << ans << endl;
    for (int x : all) {
        cout << x << " ";
    }
    cout << endl;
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