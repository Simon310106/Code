#include <bits/stdc++.h>
using namespace std;

const int N = 5e5 + 5;
int arr[N], l[N], r[N], id[N], len, n, cnt = 1, sv[N];

void build() {
    for (int i = 1; i <= cnt; i++) {
        sort(sv + l[i], sv + r[i] + 1);
    }
}

void change(int a, int b) {
    arr[a] = b;
    int begin = l[id[a]], end = r[id[a]];
    for (int i = begin; i <= end; i++) {
        sv[i] = arr[i];
    }
    sort(sv + begin, sv + end + 1);
}

int query(int a, int b, int c) {
    int begin = id[a], end = id[b], ans = 0;
    if (begin == end) {
        for (int i = a; i <= b; i++) {
            if (arr[i] >= c) {
                ans++;
            }
        }
        return ans;
    }
    for (int i = a; i <= r[begin]; i++) {
        if (arr[i] >= c) {
            ans++;
        }
    }
    for (int i = l[end]; i <= b; i++) {
        if (arr[i] >= c) {
            ans++;
        }
    }
    for (int i = begin + 1; i <= end - 1; i++) {
        int pos = lower_bound(sv + l[i], sv + r[i] + 1, c) - sv;
        ans += (r[i] - pos + 1);
    }
    return ans;
}

int main(){
    cin >> n;
    len = sqrt(n);
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        sv[i] = arr[i];
        id[i] = cnt;
        if (i % len == 0) {
            l[cnt] = i - len + 1;
            r[cnt] = i;
            cnt++;
        }
    }
    if (n % len != 0) {
        l[cnt] = n / len * len + 1;
        r[cnt] = n;
    }
    else cnt--;
    build();
    int q;
    cin >> q;
    while (q--) {
        int opt, a, b, c;
        cin >> opt >> a >> b;
        if (opt == 0) {
            cin >> c;
            cout << query(a, b, c) << endl;
        }
        else {
            change(a, b);
        }
    }
    return 0;
}