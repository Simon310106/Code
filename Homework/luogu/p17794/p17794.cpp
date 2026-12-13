#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 55;
int n, c[N], ans;

signed main(){
    cin >> n;
    int pre = 0, suf = 0;
    for (int i = 1; i <= n; i++) {
        cin >> c[i];
        ans *= 2;
        if (pre == c[i]) {
            ans++;
        }
        if (suf == c[i]) {
            ans++;
        }
        if (pre == suf) {
            ans++;
        }
        pre = suf = c[i];
    }
    cout << ans;
    return 0;
}