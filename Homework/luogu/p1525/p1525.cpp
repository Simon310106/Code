#include <bits/stdc++.h>
using namespace std;

const int N = 1e5+5;
int n, m, c[N], vis[N];
vector<pair<int, int>> g[N];

bool cmp(pair<int, int> a, pair<int, int> b) {
    return a.second < b.second;
}

bool check(int u, int color, int mid) {
    if (vis[u]) return vis[u] == color;
    vis[u] = color;
    for (auto [v, w] : g[u]) {
        if (w <= mid) continue;
        if (!check(v, 3 - color, mid)) {
            return false;
        }
    }
    return true;
}

int main(){
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int a, b;
        cin >> a >> b >> c[i];
        g[a].push_back({b, c[i]});
        g[b].push_back({a, c[i]});
    }
    sort(c + 1, c + m + 1);
    int l = 0, r = c[m];
    while (l < r - 1) {
        int mid = (l + r) >> 1;
        bool flag = 1;
        memset(vis, 0, sizeof vis);
        for (int i = 1; i <= n; i++) {
            if (!vis[i]) {
                if (!check(i, 1, mid)) {
                    flag = 0;
                    break;
                }
            }
        }
        if (flag) {
            r = mid;
        }
        else {
            l = mid;
        }
    }
    if (r < c[1]) cout << 0 << endl;
    else cout << r << endl;
    return 0;
}