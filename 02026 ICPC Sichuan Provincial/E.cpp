#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int MAXN = 2e5 + 5  ;
const int MOD  = 998244353;

int n;
int c[MAXN];
vector<int> T[MAXN];

int sz[MAXN];

ll pw2[MAXN], dp[MAXN];

void dfs0(int u, int p) {
    sz[u] = 1;
    for (int v : T[u]) {
        if (p == v) continue;
        dfs0(v, u);
        sz[u] += sz[v];
    }
}

void dfs1(int u, int p) {
    for (int v : T[u]) {
        if (p == v) continue;
        dfs1(v, u);
    }

    ll mul = 1;
    for (int v : T[u]) {
        if (p == v) continue;
        mul *= dp[v];
        mul %= MOD;
    }

    if (c[u]) {
        dp[u] = mul + pw2[sz[u] - 1];
    } else {
        dp[u] = mul;
    }

    dp[u] %= MOD;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> c[i];
    }

    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        T[u].push_back(v);
        T[v].push_back(u);
    }

    dfs0(1, 0);
    dfs1(1, 0);

    cout << dp[1] << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    pw2[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        pw2[i] = pw2[i - 1] * 2 % MOD;
    }

    int t = 1;
    while (t--) {
        solve();
    }

    return 0;
}