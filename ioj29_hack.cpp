#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

struct SparseTable {
    int n;
    vector<vector<int>> st;

    SparseTable() {}

    SparseTable(const vector<int> &a) : n(a.size()) {
        st.resize(__lg(n) + 1);
        st[0] = a;

        for (int k = 1; (1 << k) <= n; k++) {
            int len = 1 << k;
            int half = len >> 1;

            st[k].resize(n - len + 1);

            for (int i = 0; i + len <= n; i++) {
                st[k][i] = max(st[k - 1][i],
                               st[k - 1][i + half]);
            }
        }
    }

    void change(int pos, int v) {
        st[0][pos] = v;

        for (int k = 1; (1 << k) <= n; k++) {
            int len = 1 << k;
            int half = len >> 1;

            int l = max(0, pos - len + 1);
            int r = min(pos, n - len);

            for (int i = l; i <= r; i++) {
                st[k][i] = max(st[k - 1][i],
                               st[k - 1][i + half]);
            }
        }
    }

    int query(int l, int r) {
        int k = __lg(r - l + 1);
        return max(st[k][l], st[k][r - (1 << k) + 1]);
    }
};

struct BlockRMQ {
    int n, B, cnt;
    vector<SparseTable> blocks;
    SparseTable top;

    BlockRMQ() {}

    BlockRMQ(const vector<int>& a) : n(a.size()) {
        B = ceil(sqrt(n));
        cnt = (n + B - 1) / B;

        vector<int> mx(cnt);
        blocks.reserve(cnt);

        for (int i = 0; i < cnt; i++) {
            int l = i * B;
            int r = min(n, l + B);

            blocks.emplace_back(
                vector<int>(a.begin() + l, a.begin() + r)
            );

            mx[i] = blocks[i].query(0, r - l - 1);
        }

        top = SparseTable(mx);
    }

    void change(int pos, int v) {
        --pos;

        int b = pos / B;
        auto& st = blocks[b];

        int old = st.query(0, st.n - 1);

        st.change(pos % B, v);

        int now = st.query(0, st.n - 1);

        if (old != now) {
            top.change(b, now);
        }
    }

    int query(int l, int r) {
        --l, --r;

        int bl = l / B;
        int br = r / B;

        if (bl == br) {
            return blocks[bl].query(l % B, r % B);
        }

        int mx = max(
            blocks[bl].query(l % B, blocks[bl].n - 1),
            blocks[br].query(0, r % B)
        );

        if (bl + 1 <= br - 1) {
            mx = max(mx, top.query(bl + 1, br - 1));
        }

        return mx;
    }
};

const int MAXN = 1e3 + 5;

int n, m, q;
BlockRMQ a[MAXN];

void solve() {
    cin >> n >> m >> q;

    for (int i = 1; i <= n; i++) {
        vector<int> row(m);
        for (int& x : row) cin >> x;
        a[i] = BlockRMQ(row);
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

            int mx = INT_MIN;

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

    solve();

    return 0;
}