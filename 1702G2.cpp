#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int MAXN = 2e5 + 5;

const int MAXLG = 21;

int n, q;
int a[MAXN];
vector<int> T[MAXN];

int st[MAXN << 1][MAXLG], depth[MAXN], fstSeen[MAXN];
vector<int> euler(1);

void dfs(int u, int p) {
    depth[u] = depth[p] + 1;
    euler.push_back(u);
    for (int v : T[u]) {
        if (p == v) continue;
        dfs(v, u);
        euler.push_back(u);
    }
}

void init() {
    dfs(1, 0);

    for (int i = 1; i <= 2 * n - 1; i++) {
        st[i][0] = euler[i];
    }

    for (int j = 1; j < MAXLG; j++) {
        for (int i = 1; i + (1 << j) - 1 <= 2 * n - 1; i++) {
            int u = st[i][j - 1];
            int v = st[i + (1 << (j - 1))][j - 1];
            st[i][j] = (depth[u] < depth[v] ? u : v);
        }
    }

    for (int i = 1; i <= 2 * n - 1; i++) {
        if (fstSeen[euler[i]] == 0) {
            fstSeen[euler[i]] = i;
        }
    }
}

int lca(int u, int v) {
    int L = fstSeen[u], R = fstSeen[v];
    if (L > R) swap(L, R);
    int b = 31 - __builtin_clz(R - L + 1);
    int p = st[L][b], q = st[R - (1 << b) + 1][b];
    return (depth[p] < depth[q] ? p : q);
}

int dist(int u, int v) {
    return depth[u] + depth[v] - 2 * depth[lca(u, v)];
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        T[u].push_back(v);
        T[v].push_back(u);
    }

    init();

    cin >> q;
    while (q--) {

        int m; cin >> m;
        for (int i = 1; i <= m; i++) {
            cin >> a[i];
        }

        if (m < 3) {
            cout << "YES" << endl;
            continue;
        }

        bool ok = true;
        int p = a[1], q = a[2];
        int pq = dist(p, q);

        for (int i = 3; i <= m; i++) {
            int r = a[i];
            int pr = dist(p, r);
            int qr = dist(q, r);

            if (pq == pr + qr) {
                continue;
            } else if (pr == pq + qr) {
                q = r;
                pq = pr;
            } else if (qr == pq + pr) {
                p = r;
                pq = qr;
            } else {
                ok = false;
                break;
            }
        }

        cout << (ok ? "YES" : "NO") << endl;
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