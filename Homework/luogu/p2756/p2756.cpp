#include <bits/stdc++.h>
using namespace std;

const int N = 5e4 + 5;
int m, n, match[N];
bool vis[N];
vector<int> g[N];

bool dfs(int u) {
    for (int v : g[u]) {
        if (vis[v]) continue;
        vis[v] = true;
        if (match[v] == 0 || dfs(match[v])) {
            match[v] = u;
            return true;
        }
    }
    return false;
}

int main(){
    cin >> m >> n;
    int u = 0, v = 0;
    while (u != -1 && v != -1) {
        cin >> u >> v;
        g[u].push_back(v);
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        memset(vis, 0, sizeof vis);
        if (dfs(i)) ans++;
    }
    cout << ans << endl;
    for (int i = 1; i <= n; i++) {
        if (match[i]) cout << i << " " << match[i] << endl;
    }
    return 0;
}