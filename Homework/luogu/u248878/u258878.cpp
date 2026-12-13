#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int n, m, color[N];
vector<int> g[N];

bool dfs(int u) {
    for (int v : g[u]) {
        if (color[v]) {
            if (color[v] == color[u]) return false;
            continue;
        }
        if (color[u] == 1) color[v] = 2;
        else color[v] = 1;
        if (!dfs(v)) return false;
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
    color[1] = 1;
    if (dfs(1)) cout << "Yes" << endl;
    else cout << "No" << endl;
    return 0;
}