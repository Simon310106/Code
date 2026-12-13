#include <bits/stdc++.h>
using namespace std;

vector<pair<int, int>> g[27];

bool cmp(pair<int, int> a, pair<int, int> b) {
    if (a.second == b.second) {
        return a.first > b.first;
    }
    return a.second < b.second;
}

int main(){
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            char c;
            cin >> c;
            if (c != '.') {
                g[c - 'A' + 1].push_back({i, j});
            }
        }
    }
    for (int i = 1; i <= 26; i++) {
        if (!g[i].empty()) {
            sort(g[i].begin(), g[i].end(), cmp);
            for (auto [x, y] : g[i]) {
                cout << x << ',' << y << endl;
            }
        }
    }
    return 0;
}