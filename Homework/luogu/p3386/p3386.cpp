#include <bits/stdc++.h>
using namespace std;

const int N = 5e4 + 5;
int n, m, e;
vector<int> g[N];
bool vis[N];
int match[N];

bool dfs(int u) {
    for (int v : g[u]) {
        if (vis[v]) {
            continue;
        }
        vis[v] = true;
        if (match[v] == 0 || dfs(match[v])) {
            match[v] = u;
            return true;
        }
    }
    return false;
}

int main(){
    cin >> n >> m >> e;
    for (int i = 1; i <= e; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        memset(vis, 0, sizeof vis);
        if (dfs(i)) ans++;
    }
    cout << ans << endl;
    return 0;
}