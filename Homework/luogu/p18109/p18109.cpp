#include <bits/stdc++.h>
using namespace std;

int main(){
    int x, y, c;
    cin >> x >> y >> c;
    if (x <= c) {
        cout << "Fine " << c - x << endl;
    }
    else if (y <= c) {
        cout << "Quick " << c - y << endl;
    }
    else cout << "Impossible" << endl;
    return 0;
}