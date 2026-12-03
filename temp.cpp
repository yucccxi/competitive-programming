#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'

string s[1005];

vector<pair<int, int>> blank;
vector<bool> used;

int n, k;

bool check(int x, int y) {

    assert(s[x][y] != '.');
    
    // LR
    {   
        int cnt = 1;
        for (int i = x - 1; cnt < 5 && i >  0 && s[i][y] == s[x][y]; --i) ++cnt;
        for (int i = x + 1; cnt < 5 && i <= n && s[i][y] == s[x][y]; ++i) ++cnt;
        if (cnt >= 5) return true;
    }

    // UD
    {
        int cnt = 1;
        for (int j = y - 1; cnt < 5 && j >  0 && s[x][j] == s[x][y]; --j) ++cnt; 
        for (int j = y + 1; cnt < 5 && j <= n && s[x][j] == s[x][y]; ++j) ++cnt; 
        if (cnt >= 5) return true;
    }

    // LU RD
    {
        int cnt = 1;
        for (int c = 1; cnt < 5 && x - c >  0 && y - c > 0  && s[x - c][y - c] == s[x][y]; ++c) ++cnt; 
        for (int c = 1; cnt < 5 && x + c <= n && y + c <= n && s[x + c][y + c] == s[x][y]; ++c) ++cnt; 
        if (cnt >= 5) return true;
    }

    // LD RU
    {
        int cnt = 1;
        for (int c = 1; cnt < 5 && x - c >  0 && y + c <= n && s[x - c][y + c] == s[x][y]; ++c) ++cnt; 
        for (int c = 1; cnt < 5 && x + c <= n && y - c >  0 && s[x + c][y - c] == s[x][y]; ++c) ++cnt; 
        if (cnt >= 5) return true;
    }

    return false;
}

bool canWin(int turn, int pos) {

    auto &[x, y] = blank[pos];
    
    used[pos] = true;
    s[x][y] = ((turn & 1) ? 'B' : 'W');

    bool ok;
    if (check(x, y)) {
        ok = true;
    } else if (turn >= 2 * k - 1 || turn == blank.size()) {
        ok = !(turn & 1);
    } else {
        ok = true;
        for (int i = 0; i < blank.size(); i++) {
            if (used[i]) continue;
            if (canWin(turn + 1, i)) {
                ok = false;
                break;
            }
        }
    }

    s[x][y] = '.';
    used[pos] = false;

    return ok;
}

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
        s[i] = 'X' + s[i];
        for (int j = 1; j <= n; j++) {
            if (s[i][j] == '.') {
                blank.push_back({i, j});
                used.push_back(false);
            }
        }
    }

    bool ok = false;
    for (int i = 0; i < blank.size() && !ok; i++) {
        ok = ok || canWin(1, i);
    }

    cout << (ok ? "YES" : "NO") << endl;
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