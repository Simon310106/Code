#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
int a[N], b[N];
int seed[N];
vector<int> prime;

bool check(int x) {
    for (int i = 2; i * i <= x; i++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main(){
    int n, k;
    cin >> n >> k;
    int mi = 0x3f3f3f3f;
    for (int i = 1; i <= n; i++) {
        cin >> seed[i];
        mi = min(mi, seed[i]);
    }
    for (int i = mi; i >= 2; i--) {
        if (!check(i)) continue;
        int cnt = 0, flag = 0;
        for (int j = 1; j <= n; j++) {
            int tmp = seed[j] - i * (seed[j] / i);
            if (tmp > 1) {
                flag = 1;
                break;
            }
            else {
                cnt += tmp;
            }
        }
        if (cnt <= k && !flag) {
            cout << i << endl;
            return 0;
        }
    }
    cout << -1 << endl;
    return 0;
}