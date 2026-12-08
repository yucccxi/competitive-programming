#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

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

const int MAXN = 1e5 + 5;

int n, m;
ll a[MAXN];
ll pref[MAXN];

RangeFenwickTree<ll> rft;

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pref[i] = pref[i - 1] + a[i];
    }

    rft.init(n);

    while (m--) {
        int op; cin >> op;
        if (op == 1) {
            int l, r;
            ll k;
            cin >> l >> r >> k;
            rft.update(l, r, k);
        } else if (op == 2) {
            int l, r;
            cin >> l >> r;
            cout << pref[r] - pref[l - 1] + rft.query(l, r) << endl;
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