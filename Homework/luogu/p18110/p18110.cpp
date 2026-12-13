#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (j <= i - 1 || j >= n - i + 2 || i > ceil(n * 1.0 / 2)) {
                cout << ".";
            }
            else {
                cout << "*";
            }
        }
        cout << endl;
    }
    return 0;
}