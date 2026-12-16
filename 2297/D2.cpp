#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1, y = 0; return a; }
    ll g = exgcd(b, a % b, x, y);
    ll t = x;
    x = y, y = t - a / b * y;
    return g;
}
 
ll safe_exgcd(ll a, ll b, ll &x, ll &y) {
    int sa = a > 0 ? 1 : -1;
    int sb = b > 0 ? 1 : -1;
    a = abs(a), b = abs(b);
 
    ll g = exgcd(a, b, x, y);
    x *= sa, y *= sb;
 
    return g;
}

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    ll sm = 0;
    for (int i = 1; i <= n; i++) {
        sm += a[i];
    }

    ll mod = sm % m;

    ll g = __gcd(n - 1, m);

    ll mx = mod + (m - mod - 1) / g * g;

    ll ans = mx * n;
    ll need = m - 1 - mx;
    ans += need * (n - 1);

    cout << ans << endl;

    vector<ll> ops(n + 1);
    
    ll k, K;
    ll gg = safe_exgcd(n - 1, m, k, K);
    k *= (mx - mod) / gg;

    for (int i = 1; i <= n; i++) {
        ops[i] = a[i] + k;
    }

    ops[1] += need;

    for (int i = 1; i <= n; i++) {
        ops[i] = (ops[i] % m + m) % m;
    }

    for (int i = 1; i <= n; i++) {
        cout << ops[i] << " ";
    }
    cout << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}