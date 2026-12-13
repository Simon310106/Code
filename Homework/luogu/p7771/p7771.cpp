#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
vector<int> g[N], ans;
int indeg[N], outdeg[N];

void dfs(int sn) {
    while (g[sn].size()) {
        int fn = g[sn].back();
        g[sn].pop_back();
        dfs(fn);
    }
    ans.push_back(sn);
}

bool cmp(int a, int b) {
    return a > b;
}

bool solve(int n, int m) {
    int s = 0, t = 0;
    for (int i = 1; i <= n; i++) {
        sort(g[i].begin(), g[i].end(), cmp);
        if (indeg[i] + 1 == outdeg[i]) {
            if (s != 0) return 0;
            s = i;
        }
        else if (outdeg[i] + 1 == indeg[i]) {
            if (t != 0) return 0;
            t = i;
        }
        else if (outdeg[i] != indeg[i]) {
            return 0;
        }
    }
    if (s == 0) {
        for (int i = 1; i <= n; i++) {
            if (indeg[i] + outdeg[i] > 0) {
                dfs(i);
                break;
            }
        }
    }
    else {
        dfs(s);
    }
    reverse(ans.begin(), ans.end());
    return 1;
}

int main(){
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        indeg[v]++, outdeg[u]++;
    }
    if (!solve(n, m)) {
        cout << "No" << endl;
        return 0;
    }
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }
    return 0;
}