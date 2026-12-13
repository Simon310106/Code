#include <bits/stdc++.h>
using namespace std;

const int N = 1025;
vector<pair<int, int>> g[N];
vector<int> ans;
int deg[N], vis[N];

void dfs(int sn) {
    while (g[sn].size()) {
        auto [fn, id] = g[sn].back();
        g[sn].pop_back();
        if (vis[id]) {
            continue;
        }
        vis[id] = 1;
        dfs(fn);
    }
    ans.push_back(sn);
}

int main(){
    int n = 500, m;
    cin >> m;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        // n = max({n, u, v});
        g[u].push_back({v, i});
        g[v].push_back({u, i});
        deg[u]++, deg[v]++;
    }
    int s = 0;
    for (int i = 1; i <= n; i++) {
        sort(g[i].begin(), g[i].end(), greater<pair<int, int>>());
        if (deg[i] % 2 != 0) {
            if (s == 0) s = i;
        }
    }
    if (s == 0) {
        for (int i = 1; i <= n; i++) {
            if (deg[i] > 0) {
                dfs(i);
                break;
            }
        }
    }
    else {
        dfs(s);
    }
    reverse(ans.begin(), ans.end());
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << endl;
    }
    return 0;
}