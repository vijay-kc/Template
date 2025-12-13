#include <bits/stdc++.h>
using namespace std;

int n;
vector<long long> bit;

// initialize Fenwick Tree
void init(int size) {
    n = size;
    bit.assign(n + 1, 0);
}

// add val to index i (0-based)
void update(int i, long long val) {
    i++; // convert to 1-based
    while (i <= n) {
        bit[i] += val;
        i += i & (-i);
    }
}

// sum from [0 ... i]
long long query(int i) {
    i++; // convert to 1-based
    long long sum = 0;
    while (i > 0) {
        sum += bit[i];
        i -= i & (-i);
    }
    return sum;
}

// sum from [l ... r]
long long rangeQuery(int l, int r) {
    return query(r) - (l > 0 ? query(l - 1) : 0);
}


int main() {
    int n;
    cin >> n;
    init(n);

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        update(i, x);  // build
    }

    int q;
    cin >> q;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r;
            cin >> l >> r;
            cout << rangeQuery(l, r) << endl;
        } else {
            int i, val;
            cin >> i >> val;
            update(i, val); // add val at index i
        }
    }
    return 0;
}
