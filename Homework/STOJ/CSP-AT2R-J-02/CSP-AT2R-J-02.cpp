#include <bits/stdc++.h>
using namespace std;

const int N = 1e5+5;
int n, m, cnt[N];
struct node {
    int p, y, id, num;
}camp[N];

bool cmp1(node a, node b) {
    return a.y < b.y;
}

bool cmp2(node a, node b) {
    return a.id < b.id;
}

int main(){
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> camp[i].p >> camp[i].y;
        camp[i].id = i;
    }
    sort(camp + 1, camp + 1 + m, cmp1);
    for (int i = 1; i <= m; i++) {
        camp[i].num = ++cnt[camp[i].p];
    }
    sort(camp + 1, camp + 1 + m, cmp2);
    for (int i = 1; i <= m; i++) {
        printf("%06d%06d\n", camp[i].p, camp[i].num);
    }
    return 0;
}