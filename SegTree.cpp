#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> seg;

// Build segment tree
void build(vector<int>& arr, int ind, int low, int high) {
    if (low == high) {
        seg[ind] = arr[low];
        return;
    }
    int mid = (low + high) / 2;
    build(arr, 2 * ind + 1, low, mid);
    build(arr, 2 * ind + 2, mid + 1, high);
    seg[ind] = min(seg[2 * ind + 1], seg[2 * ind + 2]);
}

// Range minimum query
int query(int ind, int low, int high, int l, int r) {
    // no overlap
    if (high < l || r < low) return INT_MAX;
    // complete overlap
    if (low >= l && high <= r) return seg[ind];
    // partial overlap
    int mid = (low + high) / 2;
    int left = query(2 * ind + 1, low, mid, l, r);
    int right = query(2 * ind + 2, mid + 1, high, l, r);
    return min(left, right);
}

// Point update
void update(int ind, int low, int high, int i, int val) {
    if (low == high) {
        seg[ind] = val;
        return;
    }
    int mid = (low + high) / 2;
    if (i <= mid) update(2 * ind + 1, low, mid, i, val);
    else update(2 * ind + 2, mid + 1, high, i, val);
    seg[ind] = min(seg[2 * ind + 1], seg[2 * ind + 2]);
}

int main() {
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    seg.resize(4 * n + 1);
    build(arr, 0, 0, n - 1);

    int q;
    cin >> q;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r;
            cin >> l >> r;
            cout << query(0, 0, n - 1, l, r) << "\n";
        } else {
            int i, val;
            cin >> i >> val;
            update(0, 0, n - 1, i, val);
            arr[i] = val;
        }
    }

    return 0;
}
