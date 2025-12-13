#include <bits/stdc++.h>
using namespace std;

// DFS function for unweighted graph
void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited) {
    visited[node] = true;
    cout << node << " "; // process node
    for (int neighbor : adj[node]) {
        if (!visited[neighbor])
            dfs(neighbor, adj, visited);
    }
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n); // adjacency list

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u); // comment this line if graph is directed
    }

    vector<bool> visited(n, false);

    // DFS for all components
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs(i, adj, visited);
            cout << endl; // separate components visually
        }
    }

    return 0;
}
