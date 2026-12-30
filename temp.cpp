#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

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
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}