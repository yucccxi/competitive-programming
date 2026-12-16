#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

const int MAXN = 1e5 + 5;
const int INF  = 2e9;

struct R {
    int x, r, q, s;
};

int n, k;
R a[MAXN];

vector<pair<int, int>> allx;
vector<vector<int>> ys;

int lowbit(int x) { return x & -x; }

vector<vector<int>> tree;

void update(int idx, int d) {
    pair<int, int> pr = {a[idx].x, idx};
    int X = upper_bound(allx.begin(), allx.end(), pr) - allx.begin();
    while (X < tree.size()) {
        int Y = upper_bound(ys[X].begin(), ys[X].end(), a[idx].s) - ys[X].begin();
        while (Y <= ys[X].size()) {
            tree[X][Y] += d;
            Y += lowbit(Y);
        }
        X += lowbit(X);
    }
}

int query(int X, int y) {
    int ans = 0;
    while (X > 0) {
        int Y = upper_bound(ys[X].begin(), ys[X].end(), y) - ys[X].begin();
        while (Y > 0) {
            ans += tree[X][Y];
            Y -= lowbit(Y);
        }
        X -= lowbit(X);
    }
    return ans;
}

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        cin >> a[i].x >> a[i].r >> a[i].q;
        a[i].s = a[i].x + a[i].r;
    }

    sort(a + 1, a + 1 + n, [&](const R &u, const R &v) -> bool {
        return u.q < v.q;
    });

    for (int i = 1; i <= n; i++) {
        allx.push_back({a[i].x, i});
    }

    sort(allx.begin(), allx.end());
    allx.erase(unique(allx.begin(), allx.end()), allx.end());

    int sz = allx.size();

    ys.resize(sz + 1);

    for (int i = 1; i <= n; i++) {
        pair<int, int> pr = {a[i].x, i};
        int j = upper_bound(allx.begin(), allx.end(), pr) - allx.begin();
        while (j <= sz) {
            ys[j].push_back(a[i].s);
            j += lowbit(j);
        }
    }

    for (int i = 1; i <= sz; i++) {
        sort(ys[i].begin(), ys[i].end());
    }

    tree.resize(sz + 1);
    for (int i = 1; i <= sz; i++) {
        tree[i].resize(ys[i].size() + 1);
    }

    ll ans = 0;

    int l = 1, r = 1;
    for (int i = 1; i <= n; i++) {
        while (r <= n && a[r].q <= a[i].q + k) {
            update(r, +1);
            ++r;
        }

        while (l < r && a[l].q < a[i].q - k) {
            update(l, -1);
            ++l;
        }

        int L = lower_bound(allx.begin(), allx.end(), make_pair(a[i].x - a[i].r, -INF)) - allx.begin();
        int R = lower_bound(allx.begin(), allx.end(), make_pair(a[i].x, i)) - allx.begin();

        ll cur = query(R, INF) - query(R, a[i].x - 1)
               - query(L, INF) + query(L, a[i].x - 1);

        ans += cur;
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