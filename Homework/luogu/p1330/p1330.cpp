#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int n, m;
int vis[N];
int sum1 = 0, sum2 = 0;
vector<int> g[N];

bool dfs(int u, int color) {
    if (vis[u]) return vis[u] == color;
    vis[u] = color;
    if (color == 1) sum1++;
    else sum2++;
    for (int v : g[u]) {
        if (!dfs(v, 3 - color)) {
            return false;
        }
    }
    return true;
}

int main(){
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (vis[i]) continue;
        sum1 = sum2 = 0;
        if (!dfs(i, 1)) {
            cout << "Impossible" << endl;
            return 0;
        }
        ans += min(sum1, sum2);
    }
    cout << ans << endl;
    return 0;
}