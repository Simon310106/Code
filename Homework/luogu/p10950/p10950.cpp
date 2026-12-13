#include <bits/stdc++.h>
using namespace std;

const int N = 1 << 12;
int k, m, cntp;
string s;
int cur[N], path[N];

void dfs(int u, int e) {
    while (cur[u] < 2) {
        int nxt = cur[u]++;
        dfs((u * 2 + nxt) % m, nxt);
    }
    path[++cntp] = e;
}

int main(){
    cin >> k;
    m = 1 << (k - 1);
    for (int i = 0; i < m; i++) cur[i] = 0;
    dfs(0, -1);
    for (int i = 1; i < k; i++) s += '0';
    for (int i = cntp - 1; i >= k; i--) s += (path[i] + '0');
    cout << (1 << k) << " " << s;
    return 0;
}