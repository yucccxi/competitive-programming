#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define LL long long
#define endl '\n'

<<<<<<< HEAD
struct Vec {
    int x, y;
    Vec(int _x, int _y) : x(_x), y(_y) {}
    Vec operator+(const Vec &other) const {
        return Vec(x + other.x, y + other.y);
    }
};

void solve() {
    Vec v0(1, 2);
    Vec v1(3, 4);
    Vec v2 = v0 + v1;
    cout << v2.x << " " << v2.y << endl;
=======
const int MAXN = 1e5 + 5;

ll INF;

int n, m, q;
ll dist[MAXN][20];

void solve() {
    cin >> n >> m;

    memset(dist, 0x3f, sizeof(dist));
    memset(&INF, 0x3f, sizeof(ll));

    for (int i = 1; i <= n; i++) {
        dist[i][0] = 0;
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        int lu = 31 - __builtin_clz(u);
        int lv = 31 - __builtin_clz(v);
        assert(lu <= lv);
        int len = lv - lu;
        dist[v][len] = min(dist[v][len], (ll)w);
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j < 20; j++) {
            for (int k = 1; k < j; k++) {
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[i >> k][j - k]);
            }
        }
    }

    for (int i = n; i >= 1; i--) {
        for (int j = 1; j < 20; j++) {
            for (int k = j + 1; k < 20; k++) {
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[i >> j][k - j]);
            }
        }
    }

    cin >> q;
    while (q--) {
        int s, t;
        cin >> s >> t;
        if (s > t) swap(s, t);
        if (s == t) {
            cout << 0 << endl;
            continue;
        }

        int ls = 31 - __builtin_clz(s);
        int lt = 31 - __builtin_clz(t);
        while (ls >= 0 && lt >= 0 && (s >> ls) == (t >> lt)) --ls, --lt;
        ++ls, ++lt;

        ll ans = INF;

        while (ls < 20 && lt < 20) {
            ans = min(ans, dist[s][ls] + dist[t][lt]);
            ++ls, ++lt;
        }

        cout << (ans == INF ? -1 : ans) << endl;
    }
>>>>>>> 447364a (update)
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}

// g++ D.cpp -O2 -o out && ./out < in.txt