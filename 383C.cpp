#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

#define lc (p << 1)
#define rc (p << 1 | 1)

const int MAXN = 2e5 + 5;

int n, m;
int a[MAXN];
vector<int> T[MAXN];

int tsp, dfn[MAXN], rk[MAXN], sz[MAXN], parent[MAXN], depth[MAXN];

struct SegmentTree {
    struct Node {
        int l, r;
        int tot, tag;
    };

    int n;
    vector<Node> tree;

    void pushup(int p) {
        tree[p].tot = tree[lc].tot + tree[rc].tot;
    }

    void pushdown(int p) {
        int tag = tree[p].tag;
        if (tag != 0) {
            tree[lc].tag += tag;
            tree[lc].tot += (tree[lc].r - tree[lc].l + 1) * tag;
            tree[rc].tag += tag;
            tree[rc].tot += (tree[rc].r - tree[rc].l + 1) * tag;
            tree[p].tag = 0;
        }
    }

    int query0(int p, int l, int r) {
        if (l <= tree[p].l && tree[p].r <= r) {
            return tree[p].tot;
        }

        pushdown(p);
        int mid = (tree[p].l + tree[p].r) >> 1;
        int tot = 0;
        if (l <= mid) tot += query0(lc, l, r);
        if (r  > mid) tot += query0(rc, l, r);
        return tot;
    }

    int query(int l, int r) { return query0(1, l, r); }

    void update0(int p, int l, int r, int delta) {
        if (l <= tree[p].l && tree[p].r <= r) {
            tree[p].tag += delta;
            tree[p].tot += (tree[p].r - tree[p].l + 1) * delta;
            return;
        }

        pushdown(p);
        int mid = (tree[p].l + tree[p].r) >> 1;
        if (l <= mid) update0(lc, l, r, delta);
        if (r  > mid) update0(rc, l, r, delta);
        pushup(p);
    }

    void update(int l, int r, int delta) { update0(1, l, r, delta); }

    void init0(int p, int l, int r) {
        tree[p] = {l, r, a[l], 0};
        if (l == r) return;

        int mid = (l + r) >> 1;
        init0(lc, l, mid);
        init0(rc, mid + 1, r);
        pushup(p);
    }

    void init(int _n) {
        n = _n;
        tree.resize(4 * n);
        init0(1, 1, n);
    }

    SegmentTree() {}
    SegmentTree(int _n) : n(_n) {
        tree.resize(4 * n);
        init0(1, 1, n);
    }
};

SegmentTree st[2];

void dfs(int u, int p) {
    dfn[u] = ++tsp;
    rk[tsp] = u;
    sz[u] = 1;
    depth[u] = depth[p] + 1;
    parent[u] = p;
    for (int v : T[u]) {
        if (v == p) continue;
        dfs(v, u);
        sz[u] += sz[v];
    }
}

void solve() {
    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        T[u].push_back(v);
        T[v].push_back(u);
    }

    st[0] = SegmentTree(n);
    st[1] = SegmentTree(n);

    dfs(1, 0);

    while (m--) {
        int op; cin >> op;
        int x, val;
        if (op == 1) {
            cin >> x >> val;
            
            SegmentTree &u = st[depth[x] & 1];
            SegmentTree &v = st[depth[x]];

            u.update(dfn[x], dfn[x] + sz[x] - 1, +val);
            v.update(dfn[x], dfn[x] + sz[x] - 1, -val);
        } else if (op == 2) {
            cin >> x;

            SegmentTree &u = st[depth[x] & 1];
            SegmentTree &v = st[depth[x]];

            int X = u.query(dfn[x], dfn[x]);
            int Y = (x == 1 ? 0 : v.query(dfn[parent[x]], dfn[parent[x]]));

            cout << X - Y << endl;

        } else assert(false);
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