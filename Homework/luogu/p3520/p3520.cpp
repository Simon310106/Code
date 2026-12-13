#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;
int n, m;
vector<pair<int, int>> g[N];
vector<int> ans[N];
stack<int> st;
int deg[N], s[N], t[N], vis[N], flag[N], k;

void dfs(int u) {
    while (g[u].size()) {
        auto [v, id] = g[u].back();
        g[u].pop_back();
        if (vis[id]) continue;
        vis[id] = 1;
        dfs(v);
    }
    if (flag[u] == 1) {
        ans[++k].push_back(u);
        while (st.top() != u) {
            int tmp = st.top(); st.pop();
            ans[k].push_back(tmp);
            flag[tmp] = 0;
        }
        ans[k].push_back(u);
    }
    else {
        flag[u] = 1;
        st.push(u);
    }
}

int main(){
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int a, b, l, r;
        cin >> a >> b >> l >> r;
        if (l == r) continue;
        g[a].push_back({b, i});
        g[b].push_back({a, i});
        deg[a]++, deg[b]++;
        s[i] = l, t[i] = r;
    }
    for (int i = 1; i <= n; i++) {
        if (deg[i] & 1 != 0) {
            cout << "NIE" << endl;
            return 0;
        }
    }
    for (int i = 1; i <= n; i++) {
        if (deg[i] != 0) {
            dfs(i);
        }
    }
    cout << k << endl;
    for (int i = 1; i <= k; i++) {
        cout << ans[i].size() - 1 << " ";
        for (int x : ans[i]) cout << x << " ";
        cout << endl;
    }
    return 0;
}