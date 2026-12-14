#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int MAXN = 2e5 + 5;
const int INF  = 2e9;

int n;
int a[MAXN], b[MAXN], c[MAXN];

vector<int> T[MAXN];

ll ans = 0;

// 01, 10
int cnt[MAXN][2];

void dfs0(int u, int p, int best) {

    best = min(best, a[u]);

    cnt[u][0] = (b[u] == 0 && c[u] == 1);
    cnt[u][1] = (b[u] == 1 && c[u] == 0);
    
    for (int v : T[u]) {
        if (v == p) continue;
        dfs0(v, u, best);
        cnt[u][0] += cnt[v][0];
        cnt[u][1] += cnt[v][1];
    }

    int c = min(cnt[u][0], cnt[u][1]);
    ans += 2LL * c * best;

    cnt[u][0] -= c;
    cnt[u][1] -= c;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i] >> b[i] >> c[i];
    }

    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        T[u].push_back(v);
        T[v].push_back(u);
    }

    dfs0(1, 0, INF);

    if (cnt[1][0] != cnt[1][1]) {
        cout << -1 << endl;
        return;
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