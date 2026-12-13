#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int head, cnt;
int key[N], cntNum[N], lc[N], rc[N], height[N], sz[N];

void up(int i) {
    sz[i] = sz[lc[i]] + sz[rc[i]] + cntNum[i];
    height[i] = max(height[lc[i]], height[rc[i]]) + 1;
}

int leftRotate(int i) {
    int r = rc[i];
    rc[i] = lc[r];
    lc[r] = i;
    up(i);
    up(r);
    return r;
}

int rightRotate(int i) {
    int l = lc[i];
    lc[i] = rc[l];
    rc[l] = i;
    up(i);
    up(l);
    return l;
}

int maintain(int i) {
    int lh = height[lc[i]];
    int rh = height[rc[i]];
    if (lh - rh > 1) {
        int l = lc[i];
        if (height[lc[l]] >= height[rc[l]]) {
            i = rightRotate(i);
        }
        else {
            lc[i] = leftRotate(lc[i]);
            i = rightRotate(i);
        }
    }
    else if (rh - lh > 1) {
        int r = rc[i];
        if (height[rc[r]] >= height[lc[r]]) {
            i = leftRotate(i);
        }
        else {
            rc[i] = rightRotate(rc[i]);
            i = leftRotate(i);
        }
    }
    return i;
}

int add(int i, int num) {
    if (!i) {
        ++cnt;
        key[cnt] = num;
        cntNum[cnt] = sz[cnt] = height[cnt] = 1;
        return cnt;
    }
    if (key[i] == num) {
        cntNum[i]++;
    }
    else if (num < key[i]) {
        lc[i] = add(lc[i], num);
    }
    else {
        rc[i] = add(rc[i], num);
    }
    up(i);
    return maintain(i);
}

int getRank(int i, int num) {
    if (!i) return 1;
    if (key[i] >= num) {
        return getRank(lc[i], num);
    }
    return sz[lc[i]] + cntNum[i] + getRank(rc[i], num);
}

int removeMostLeft(int i, int p) {
    if (i == p) {
        return rc[i];
    }
    lc[i] = removeMostLeft(lc[i], p);
    up(i);
    return maintain(i);
}

int remove(int i, int num) {
    if (key[i] > num) {
        lc[i] = remove(lc[i], num);
    }
    else if (key[i] < num) {
        rc[i] = remove(rc[i], num);
    }
    else {
        if (cntNum[i] > 1) {
            cntNum[i]--;
        }
        else {
            if (!lc[i]) return rc[i];
            if (!rc[i]) return lc[i];
            int p = rc[i];
            while (lc[p]) p = lc[p];
            rc[i] = removeMostLeft(rc[i], p);
            lc[p] = lc[i];
            rc[p] = rc[i];
            i = p;
        }
    }
    up(i);
    return maintain(i);
}

int kth(int i, int k) {
    int ls = sz[lc[i]];
    if (k <= ls) return kth(lc[i], k);
    if (k <= ls + cntNum[i]) return key[i];
    return kth(rc[i], k - ls - cntNum[i]);
}

int predecessor(int num) {
    int i = head, ans = INT_MIN;
    while (i) {
        if (key[i] < num) {
            ans = key[i];
            i = rc[i];
        }
        else {
            i = lc[i];
        }
    }
    return ans;
}

int successor(int num) {
    int i = head, ans = INT_MAX;
    while (i) {
        if (key[i] > num) {
            ans = key[i];
            i = lc[i];
        }
        else {
            i = rc[i];
        }
    }
    return ans;
}

int main(){
    int n;
    cin >> n;
    while (n--) {
        int opt, x;
        cin >> opt >> x;
        if (opt == 1) {
            head = add(head, x);
        }
        else if (opt == 2) {
            if (getRank(head, x) != getRank(head, x + 1)) {
                head = remove(head, x);
            }
        }
        else if (opt == 3) {
            cout << getRank(head, x) << endl;
        }
        else if (opt == 4) {
            cout << kth(head, x) << endl;
        }
        else if (opt == 5) {
            cout << predecessor(x) << endl;
        }
        else if (opt == 6) {
            cout << successor(x) << endl;
        }
    }
    return 0;
}