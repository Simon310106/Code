#include <iostream>
#define int long long
using namespace std;

const int N = 2e5 + 5;
int a[N], ans;

signed main(){
    freopen("xorblock.in", "r", stdin);
    freopen("xorblock.out", "w", stdout);
    int n;
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &a[i]);
    }
    ans = n;
    for (int r = 1; r <= n; r++) {
        int cur = a[r];
        for (int l = r - 1; l >= max(l - 21, 1ll); l--) {
            if (cur & a[l]) break;
            cur |= a[l];
            ans++;
        }
    }
    printf("%lld", ans);
    return 0;
}