#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5+5;
int a[N], b[N], sum = 0;
int n, k;

bool check(int c) {
    int e = c, cnt = k;
    bool flag = 1;
    for (int i = 1; i <= n; i++) {
        if (c - a[i] < 0) return false;
        if (e - a[i] < 0) {
            if (cnt == 0) return false;
            if (e - a[i] < 0) {
                cnt--;
                e = c;
                flag = 0;
            }
        }
        e -= a[i];
        if (flag) {
            e += b[i];
            if (e > c) {
                e = c;
            }
        }
    }
    return true;
}

signed main(){
    cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        cin >> a[i] >> b[i];
        sum += a[i];
    }
    int l = 1, r = sum;
    while (l + 1 < r) {
        int mid = (l + r) / 2;
        if (check(mid)) {
            r = mid;
        }
        else {
            l = mid;
        }
    }
    cout << r;
    return 0;
}