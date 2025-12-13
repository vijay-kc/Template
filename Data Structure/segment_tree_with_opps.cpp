#include <bits/stdc++.h>
using namespace std;

class SegTree {
public:
    vector<int> seg, lazy;
    int n;
    // init
    SegTree(vector<int>& arr) {
        n = arr.size();
        seg.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
        build(0, 0, n - 1, arr);
    }
    
    // build function for range min
    void build(int ind, int low, int high, vector<int>& arr) {
        if (low == high) {
            seg[ind] = arr[low];
            return;
        }
        int mid = (low + high) / 2;
        build(2 * ind + 1, low, mid, arr);
        build(2 * ind + 2, mid + 1, high, arr);
        seg[ind] = min(seg[2 * ind + 1], seg[2 * ind + 2]);
    }
    // lazy propagation
    void push(int ind, int low, int high) {
        if (lazy[ind] != 0) {
            seg[ind] += lazy[ind];
            if (low != high) {
                lazy[2 * ind + 1] += lazy[ind];
                lazy[2 * ind + 2] += lazy[ind];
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
        rangeUpdate(2 * ind + 1, low, mid, l, r, val);
        rangeUpdate(2 * ind + 2, mid + 1, high, l, r, val);
        seg[ind] = min(seg[2 * ind + 1], seg[2 * ind + 2]);
    }

    // Point update: set index i to val
    void pointUpdate(int ind, int low, int high, int i, int val) {
        //propagate 
        push(ind, low, high);
        if (low == high) { // for single element 
            seg[ind] = val;
            return;
        }
        int mid = (low + high) / 2;
        if (i <= mid) pointUpdate(2 * ind + 1, low, mid, i, val);
        else pointUpdate(2 * ind + 2, mid + 1, high, i, val);
        seg[ind] = min(seg[2 * ind + 1], seg[2 * ind + 2]);
    }

    // Range minimum query [l, r]
    int query(int ind, int low, int high, int l, int r) {
        // propagate
        push(ind, low, high);
        if (high < l || low > r) return INT_MAX; // no overlap
        if (low >= l && high <= r) return seg[ind]; // complete overlap
        int mid = (low + high) / 2;
        int left = query(2 * ind + 1, low, mid, l, r);
        int right = query(2 * ind + 2, mid + 1, high, l, r);
        return min(left, right);
    }
};

int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];

    SegTree sg(arr);

    int q;
    cin >> q;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) { // range minimum query
            int l, r;
            cin >> l >> r;
            cout << sg.query(0, 0, n - 1, l, r) << "\n";
        } 
        else if (type == 2) { // point update
            int i, val;
            cin >> i >> val;
            sg.pointUpdate(0, 0, n - 1, i, val);
        } 
        else if (type == 3) { // range update
            int l, r, val;
            cin >> l >> r >> val;
            sg.rangeUpdate(0, 0, n - 1, l, r, val);
        }
    }

    return 0;
}

