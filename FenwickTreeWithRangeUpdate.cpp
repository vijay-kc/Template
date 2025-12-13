#include <bits/stdc++.h>
using namespace std;

int n;
vector<long long> bit1, bit2;

// initialize BITs
void init(int size) {
    n = size;
    bit1.assign(n + 2, 0); // n+2 to be safe for r+1 updates
    bit2.assign(n + 2, 0);
}

// internal update for BIT
void add(vector<long long> &bit, int i, long long val) {
    i++; // 1-based
    while (i <= n) {
        bit[i] += val;
        i += i & (-i);
    }
}

// internal prefix sum for BIT
long long sum(vector<long long> &bit, int i) {
    i++; // 1-based
    long long res = 0;
    while (i > 0) {
        res += bit[i];
        i -= i & (-i);
    }
    return res;
}

// range update: add val to [l, r]
void rangeUpdate(int l, int r, long long val) {
    add(bit1, l, val);
    add(bit1, r + 1, -val);
    add(bit2, l, val * (l - 1));
    add(bit2, r + 1, -val * r);
}

// prefix sum at index i
long long prefixQuery(int i) {
    return sum(bit1, i) * i - sum(bit2, i);
}

// range sum [l, r]
long long rangeQuery(int l, int r) {
    return prefixQuery(r) - (l > 0 ? prefixQuery(l - 1) : 0);
}

int main() {
    cin >> n;
    init(n);

    // read initial array
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        rangeUpdate(i, i, x); // point update as a range update
    }

    int q;
    cin >> q;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r;
            cin >> l >> r;
            cout << rangeQuery(l, r) << "\n";
        } else {
            int l, r;
            long long val;
            cin >> l >> r >> val;
            rangeUpdate(l, r, val);
        }
    }

    return 0;
}
