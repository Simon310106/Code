#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int n;
int h[N], l[N], r[N];
int choose[N], ans[N];
int del[N];

int get(int x) {
    if (!l[x]) return r[x];
    if (!r[x]) return l[x];
    if (abs(h[x] - h[l[x]]) <= abs(h[x] - h[r[x]])) return l[x];
    return r[x];
}

int main(){
    cin >> n;
    int round = 0;
    vector<int> q;
    for (int i = 1; i <= n; i++) {
        cin >> h[i];
        l[i] = i - 1;
        r[i] = i + 1;
        q.push_back(i);
    }
    r[n] = 0;
    while (!q.empty()) {
        round++;
        int len = 0;
        for (int x : q) {
            int y = get(x);
            if (y == 0 || ans[x] != 0 || ans[y] != 0 || x != get(y)) continue;
            ans[x] = ans[y] = round;
            del[++len] = x;
            del[++len] = y;
        }
        if (len == 0) break;
        q.clear();
        for (int i = 1 ; i <= len; i++) {
            int x = del[i];
            int pre = l[x], nxt = r[x];
            if (nxt != 0) {
                l[nxt] = pre;
                if (ans[nxt] == 0) q.push_back(nxt);
            }
            if (pre != 0) {
                r[pre] = nxt;
                if (ans[pre] == 0) q.push_back(pre);
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        cout << ans[i] << ' ';
    }
    return 0;
}