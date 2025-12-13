#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> seg, lazy;

// Build segment tree
void build(vector<int>& arr, int ind, int low, int high) {
    if (low == high) {
        seg[ind] = arr[low];
        return;
    }
    int mid = (low + high) / 2;
    build(arr, 2*ind + 1, low, mid);
    build(arr, 2*ind + 2, mid + 1, high);
    seg[ind] = min(seg[2*ind + 1], seg[2*ind + 2]);
}

// Propagate lazy updates
void push(int ind, int low, int high) {
    if (lazy[ind] != 0) {
        seg[ind] += lazy[ind];
        if (low != high) {
            lazy[2*ind + 1] += lazy[ind];
            lazy[2*ind + 2] += lazy[ind];
        }
        lazy[ind] = 0;
    }
}

// Range update: add val to [l, r]
void rangeUpdate(int ind, int low, int high, int l, int r, int val) {
    push(ind, low, high);
    if (high < l || low > r) return; // no overlap
    if (low >= l && high <= r) { // complete overlap
        lazy[ind] += val;
        push(ind, low, high);
        return;
    }
    int mid = (low + high) / 2;
    rangeUpdate(2*ind + 1, low, mid, l, r, val);
    rangeUpdate(2*ind + 2, mid+1, high, l, r, val);
    seg[ind] = min(seg[2*ind + 1], seg[2*ind + 2]);
}

// Range minimum query [l, r]
int query(int ind, int low, int high, int l, int r) {
    push(ind, low, high);
    if (high < l || low > r) return INT_MAX; // no overlap
    if (low >= l && high <= r) return seg[ind]; // complete overlap
    int mid = (low + high) / 2;
    int left = query(2*ind + 1, low, mid, l, r);
    int right = query(2*ind + 2, mid+1, high, l, r);
    return min(left, right);
}

int main() {
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    seg.assign(4*n + 1, 0);
    lazy.assign(4*n + 1, 0);
    build(arr, 0, 0, n-1);

    int q;
    cin >> q;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) { // range query
            int l, r;
            cin >> l >> r;
            cout << query(0, 0, n-1, l, r) << "\n";
        } else { // range update
            int l, r, val;
            cin >> l >> r >> val;
            rangeUpdate(0, 0, n-1, l, r, val);
        }
    }

    return 0;
}
