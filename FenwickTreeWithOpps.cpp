#include <bits/stdc++.h>
using namespace std;

class Fenwick{
public:
    int n;
    vector<long long> bit;

    Fenwick(int n)
    {
        this->n = n;
        bit.assign(n + 1, 0);
    }

    // Add val to index i (0-based index)
    void update(int i, long long val)
    {
        i++; // convert to 1-based
        while (i <= n)
        {
            bit[i] += val;
            i += i & (-i);
        }
    }

    // Query sum from [0 ... i]
    long long query(int i)
    {
        i++; // convert to 1-based
        long long sum = 0;
        while (i > 0)
        {
            sum += bit[i];
            i -= i & (-i);
        }
        return sum;
    }

    // Query sum from [l ... r]
    long long rangeQuery(int l, int r)
    {
        return query(r) - (l > 0 ? query(l - 1) : 0);
    }
};
int main()
{
    int n;
    cin >> n;
    Fenwick fw(n);

    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        fw.update(i, x);
    }

    cout << fw.rangeQuery(2, 5) << endl;

    return 0;
}