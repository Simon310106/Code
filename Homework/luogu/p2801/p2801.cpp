#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
int arr[N], l[N], r[N], id[N], len, cnt = 1, sv[N];
int lazy[N];

void build() {
    for (int i = 1; i <= cnt; i++) {
        sort(sv + l[i], sv + r[i] + 1);
    }
}

void modify(int a, int b, int w) {
    int begin = id[a], end = id[b];
    if (begin == end) {
        for (int i = a; i <= b; i++) {
            arr[i] += w;
        }
    }
    else {
        for (int i = a; i <= r[begin]; i++) {
            arr[i] += w;
        }
        for (int i = l[end]; i <= b; i++) {
            arr[i] += w;
        }
        for (int i = l[begin]; i <= r[begin]; i++) {
            sv[i] = arr[i];
        }
        for (int i = l[end]; i <= r[end]; i++) {
            sv[i] = arr[i];
        }
        sort(sv + l[begin], sv + r[begin] + 1);
        sort(sv + l[end], sv + r[end] + 1);
    }
    for (int i = begin + 1; i <= end - 1; i++) {
        lazy[i] += w;
    }
}

int query(int a, int b, int c) {
    int begin = id[a], end = id[b], ans = 0;
    if (begin == end) {
        for (int i = a; i <= b; i++) {
            if (arr[i] + lazy[begin] >= c) {
                ans++;
            }
        }
        return ans;
    }
    for (int i = a; i <= r[begin]; i++) {
        if (arr[i] + lazy[begin] >= c) {
            ans++;
        }
    }
    for (int i = l[end]; i <= b; i++) {
        if (arr[i] + lazy[end] >= c) {
            ans++;
        }
    }
    for (int i = begin + 1; i <= end - 1; i++) {
        int pos = lower_bound(sv + l[i], sv + r[i] + 1, c - lazy[i]) - sv;
        ans += (r[i] - pos + 1);
    }
    return ans;
}

int main(){
    int n, q;
    cin >> n >> q;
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
    while (q--) {
        char opt;
        int l, r, w;
        cin >> opt >> l >> r >> w;
        if (opt == 'M') {
            modify(l, r, w);
        }
        else {
            cout << query(l, r, w) << endl;
        }
    }
    return 0;
}