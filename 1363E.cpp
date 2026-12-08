#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int MAXN = 2e5 + 5;

template<typename T>
struct FenwickTree {
    
    int n;
    vector<T> tree;

    FenwickTree() {}
    FenwickTree(int _n) : n(_n) {
        tree.resize(n + 1);
    }

    void init(int _n) {
        n = _n;
        tree.resize(n + 1);
    }

    int lowbit(int x) { return x & -x; }

    void update(int pos, T d) {
        while (pos <= n) {
            tree[pos] += d;
            pos += lowbit(pos);
        }
    }

    T prefix(int pos) {
        T ans = 0;
        while (pos > 0) {
            ans += tree[pos];
            pos -= lowbit(pos);
        }
        return ans;
    }
};

template<typename T>
struct RangeFenwickTree {

    int n;
    FenwickTree<T> dft, idft;

    RangeFenwickTree() {}
    RangeFenwickTree(int _n) : n(_n) {
        dft.init(n);
        idft.init(n);
    }

    void init(int _n) {
        n = _n;
        dft.init(n);
        idft.init(n);
    }

    void update(int l, int r, T d) {
        dft.update(l, +d);
        dft.update(r + 1, -d);
        idft.update(l, l * (+d));
        idft.update(r + 1, (r + 1) * (-d));
    }

    T prefix(int pos) {
        return (pos + 1) * dft.prefix(pos) - idft.prefix(pos);
    }

    T query(int l, int r) {
        return prefix(r) - prefix(l - 1);
    }
};

int n;
int a[MAXN], b[MAXN], c[MAXN];

vector<int> T[MAXN];

// 01, 10
int cnt[MAXN][2], pref[MAXN][2], sz[MAXN], dfn[MAXN], rk[MAXN], tsp;

priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

RangeFenwickTree<int> marked, decrease;

void dfs0(int u, int p) {

    dfn[u] = ++tsp;
    rk[tsp] = u;

    sz[u] = 1;
    cnt[u][0] = (b[u] == 0 && c[u] == 1);
    cnt[u][1] = (b[u] == 1 && c[u] == 0);
    for (int v : T[u]) {
        if (v == p) continue;
        dfs0(v, u);
        sz[u] += sz[v];
        cnt[u][0] += cnt[v][0];
        cnt[u][1] += cnt[v][1];
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i] >> b[i] >> c[i];
    }

    marked.init(n);
    decrease.init(n);

    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        T[u].push_back(v);
        T[v].push_back(u);
    }

    dfs0(1, 0);

    if (cnt[1][0] != cnt[1][1]) {
        cout << -1 << endl;
        return;
    }

    for (int i = 1; i <= n; i++) {
        pref[i][0] = pref[i - 1][0] + cnt[rk[i]][0];
        pref[i][1] = pref[i - 1][1] + cnt[rk[i]][1];
    }

    for (int i = 1; i <= n; i++) {
        pq.push({a[i], i});
    }

    ll ans = 0;

    while (pq.size() > 0) {
        auto &[val, pos] = pq.top();
        pq.pop();

        if (marked.query(dfn[pos], dfn[pos])) {
            continue;
        }

        int L = dfn[pos], R = dfn[pos] + sz[pos] - 1;
        int dec = decrease.query(L, R);

        int cnt0 = pref[R][0] - pref[L - 1][0];
        int cnt1 = pref[R][1] - pref[L - 1][1];

        ans += (ll)min(cnt0, cnt1) * val;



        marked.update(L, R, +1);
    }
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