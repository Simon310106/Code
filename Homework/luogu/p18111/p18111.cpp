#include <bits/stdc++.h>
using namespace std;

bool vis[30];

int main(){
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        string s;
        cin >> s;
        int cnt = 0;
        memset(vis, 0, sizeof vis);
        for (int i = 0; i < s.size(); i++) {
            if (s[i] >= 'A' && s[i] <= 'Z') {
                if (!vis[s[i] - 'A']) {
                    cnt++;
                    vis[s[i] - 'A'] = 1;
                }
            }
            else {
                if (!vis[s[i] - 'a']) {
                    cnt++;
                    vis[s[i] - 'a'] = 1;
                }
            }
        }
        if (cnt == 5) cout << "Yes\n";
        else cout << "No\n";
    }
    return 0;
}