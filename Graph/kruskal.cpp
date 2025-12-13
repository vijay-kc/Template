#include <bits/stdc++.h>
using namespace std;

// Edge structure
struct Edge {
    int u, v, w; // u = start node, v = end node, w = weight
    bool operator<(const Edge& other) const {
        return w < other.w; // sort edges by weight
    }
};

// Union-Find (Disjoint Set) structures
vector<int> parent, rankUF;

// Find with path compression
int find(int u) {
    if (parent[u] != u) 
        parent[u] = find(parent[u]); // path compression
    return parent[u];
}

// Union by rank
bool unite(int u, int v) {
    u = find(u);
    v = find(v);
    if (u == v) return false; // already in same set

    if (rankUF[u] < rankUF[v]) swap(u, v); // attach smaller rank under larger
    parent[v] = u;
    if (rankUF[u] == rankUF[v]) rankUF[u]++;
    return true;
}

// Kruskal's algorithm
long long kruskal(int n, vector<Edge>& edges) {
    sort(edges.begin(), edges.end()); // sort edges by weight

    parent.resize(n);         // initialize parent array
    rankUF.assign(n, 0);      // initialize rank array
    iota(parent.begin(), parent.end(), 0); // each node is its own parent

    long long mst_weight = 0; // store total weight of MST

    for (auto &e : edges) {
        if (unite(e.u, e.v)) // if edge connects two different components
            mst_weight += e.w; // include it in MST
    }

    return mst_weight;
}

int main() {
    int n, m;
    cin >> n >> m; // n = number of nodes, m = number of edges

    vector<Edge> edges(m);
    for (int i = 0; i < m; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].w; // input edges

    cout << kruskal(n, edges) << "\n"; // print MST weight
    return 0;
}
