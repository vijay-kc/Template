#include <bits/stdc++.h>
using namespace std;

// DFS (Depth-First Search) for a tree
void dfs(int node, int parent, vector<vector<int>>& tree) {
    cout << node << " "; // process node

    for (int child : tree[node]) {
        if (child != parent) { // avoid going back to parent
            dfs(child, node, tree);
        }
    }
}

// Example usage:
int main() {
    int n;
    cin >> n;
    vector<vector<int>> tree(n);
    for (int i = 0; i < n-1; i++) {
        int u, v;
        cin >> u >> v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }

    dfs(0, -1, tree); // start DFS from root
    cout << "\n";
    return 0;
}

