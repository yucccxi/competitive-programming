#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int INF = 2e9;

#define lc ((p) << 1)
#define rc ((p) << 1 | 1)

struct SegmentTree {
    struct Node {
        int l, r;
        int mx;
    };

    int n;
    vector<Node> tree;

    void build(int p, int l, int r) {
        tree[p] = {l, r, 0};
        if (l == r) return;

        int mid = (l + r) >> 1;
        build(lc, l, mid);
        build(rc, mid + 1, r);
    }

    void __change(int p, int pos, int v) {
        if (tree[p].l == tree[p].r) {
            assert(tree[p].l == pos);
            tree[p].mx = v;
            return;
        }

        int mid = (tree[p].l + tree[p].r) >> 1;
        if (pos <= mid) __change(lc, pos, v);
        else            __change(rc, pos, v);
        tree[p].mx = max(tree[lc].mx, tree[rc].mx);
    }

    void change(int pos, int v) { __change(1, pos, v); }

    int __query(int p, int l, int r) {
        if (l <= tree[p].l && tree[p].r <= r) {
            return tree[p].mx;
        }

        int mid = (tree[p].l + tree[p].r) >> 1;
        
        int mx = -INF;
        if (l <= mid) mx = max(mx, __query(lc, l, r));
        if (r >  mid) mx = max(mx, __query(rc, l, r));
        return mx;
    }

    int query(int l, int r) { return __query(1, l, r); }

    SegmentTree() {}
    SegmentTree(int _n) : n(_n) {
        tree.resize(4 * n);
        build(1, 1, n);
    }
};

const int MAXN = 1e3 + 5;

int n, m, q;
SegmentTree a[MAXN];

void solve() {
    cin >> n >> m >> q;
    for (int i = 1; i <= n; i++) {
        a[i] = SegmentTree(m + 1);
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int x; cin >> x;
            a[i].change(j, x);
        }
    }

    while (q--) {
        int op;
        cin >> op;

        if (op == 1) {
            int x, y, v;
            cin >> x >> y >> v;
            a[x].change(y, v);
        } else {
            int x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;
            int mx = -INF;
            for (int i = x1; i <= x2; i++) {
                mx = max(mx, a[i].query(y1, y2));
            }

            cout << mx << endl;
        }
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