#include <bits/stdc++.h>
using namespace std;

const int N = 5000;
vector<pair<int, int>> g[N];
vector<int> ans;
bool vis[N];
int deg[N];

void dfs(int u) {
    while (g[u].size()) {
        auto [v, id] = g[u].back();
        g[u].pop_back();
        if (vis[id]) {
            continue;
        }
        vis[id] = 1;
        dfs(v);
    }
    ans.push_back(u);
}

int ctoi(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (c - 'A' + 1);
    }
    else {
        return (c - 'a' + 1 + 26);
    }
}

char itoc(int x) {
    if (x >= 1 && x <= 26) return char(x + 'A' - 1);
    else return char(x - 26 + 'a' - 1);
}

int main(){
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        char u, v;
        cin >> u >> v;
        int x = ctoi(u), y = ctoi(v);
        g[x].push_back({y, i});
        g[y].push_back({x, i});
        deg[x]++, deg[y]++;
    }
    int s = 0, cnt = 0;
    for (int i = 1; i <= 52; i++) {
        sort(g[i].begin(), g[i].end(), greater<pair<int, int>>());
        if (deg[i] % 2 != 0) {
            if (s == 0) s = i;
            cnt++;
        }
    }
    if (cnt != 0 && cnt != 2) {
        cout << "No Solution" << endl;
        return 0;
    }
    if (s == 0) {
        for (int i = 1; i <= 52; i++) {
            if (deg[i] > 0) {
                s = i;
                break;
            }
        }
    }
    if  (s == 0) {
        cout << "No Solution" << endl;
        return 0;
    }
    dfs(s);
    reverse(ans.begin(), ans.end());
    if (ans.size() != n + 1) {
        cout << "No Solution" << endl;
        return 0;
    }
    for (int c : ans) {
        cout << itoc(c);
    }
    return 0;
}