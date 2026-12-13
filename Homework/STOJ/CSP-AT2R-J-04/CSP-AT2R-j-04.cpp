#include <bits/stdc++.h>
using namespace std;

const int N = 5005;
struct node {
    int a, b;
}c[N];

bool cmp(node x, node y) {
    if (x.a != y.b) {
        return x.a > y.a;
    }
    return x.b < y.b;
}

int main(){
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> c[i].a;
    }
    for (int i = 1; i <= n; i++) {
        cin >> c[i].b;
    }

    return 0;
}