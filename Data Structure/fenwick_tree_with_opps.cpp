#include <bits/stdc++.h>
using namespace std;

class Fenwick {
public:
    int n;
    vector<long long> bit1, bit2;
    //inti 
    Fenwick(int n) {
        this->n = n;
        bit1.assign(n + 1, 0);
        bit2.assign(n + 1, 0);
    }

    // Internal point update for BIT
    void add(vector<long long>& bit, int i, long long val) {
        i++; // 1-based indexing
        while (i <= n) {
            bit[i] += val;
            i += i & (-i);
        }
    }

    // Internal prefix sum query for BIT
    long long sum(vector<long long>& bit, int i) {
        i++; // 1-based indexing
        long long res = 0;
        while (i > 0) {
            res += bit[i];
            i -= i & (-i);
        }
        return res;
    }

    // Range add: add val to all elements in [l, r]
    void rangeUpdate(int l, int r, long long val) {
        add(bit1, l, val);
        add(bit1, r + 1, -val);
        add(bit2, l, val * (l - 1));
        add(bit2, r + 1, -val * r);
    }

    // Prefix sum up to index i
    long long prefixQuery(int i) {
        return sum(bit1, i) * i - sum(bit2, i);
    }

    // Range sum query [l, r]
    long long rangeQuery(int l, int r) {
        return prefixQuery(r) - (l > 0 ? prefixQuery(l - 1) : 0);
    }

    // Point update (add val to index i)
    void pointUpdate(int i, long long val) {
        rangeUpdate(i, i, val);
    }
};

int main() {
    int n;
    cin >> n;
    vector<long long> arr(n);
    Fenwick fw(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        fw.pointUpdate(i, arr[i]); // initialize
    }

    int q;
    cin >> q;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) { // Range sum query
            int l, r;
            cin >> l >> r;
            cout << fw.rangeQuery(l, r) << "\n";
        } 
        else if (type == 2) { // Point update
            int i;
            long long val;
            cin >> i >> val;
            fw.pointUpdate(i, val);
        } 
        else if (type == 3) { // Range update
            int l, r;
            long long val;
            cin >> l >> r >> val;
            fw.rangeUpdate(l, r, val);
        }
    }

    return 0;
}