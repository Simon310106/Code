#include <bits/stdc++.h>
using namespace std;

const int N = 3e5 + 5;
int a[N], n;
vector<int> g[N];
int fa[N][26];
int dep[N], delta[N];

void dfs(int x, int father) {
    dep[x] = dep[father] + 1;
    fa[x][0] = father;
    for (int i = 1; i < 20; i++) {
        fa[x][i] = fa[fa[x][i - 1]][i - 1];
    }
    for (int i = 0; i < g[x].size(); i++) {
        int v = g[x][i];
        if (v == father) {
            continue;
        }
        dfs(v, x);
    }
}

int find(int x, int y) {
    if (dep[x] < dep[y]) {
        swap(x, y);
    }
    int diff = dep[x] - dep[y];
    for (int i = 0; i < 20; i++) {
        if (diff & (1 << i)) {
            x = fa[x][i];
        }
    }
    if (x == y) {
        return x;
    }
    for (int i = 19; i >= 0; i--) {
        if (fa[x][i] != fa[y][i]) {
            x = fa[x][i];
            y = fa[y][i];
        }
    }
    return fa[x][0];
}

void solve(int u) {
    for (int v : g[u]) {
        if (v == fa[u][0]) continue;
        solve(v);
        delta[u] += delta[v];
    }
}

int main(){
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    for (int i = 1; i < n; i++) {
        int lca = find(a[i], a[i + 1]);
        delta[a[i]]++;
        delta[a[i + 1]]++;
        delta[lca]--;
        delta[fa[lca][0]]--;
    }
    solve(1);
    for (int i = 2; i <= n; i++) {
        delta[a[i]]--;
    }
    for (int i = 1; i <= n; i++) {
        cout << delta[i] << "\n";
    }
    return 0;
}