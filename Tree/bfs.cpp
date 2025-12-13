#include <bits/stdc++.h>
using namespace std;

// BFS (Breadth-First Search) for a tree
void bfs(int root, vector<vector<int>>& tree) {
    int n = tree.size();
    vector<bool> visited(n, false);
    queue<int> q;

    visited[root] = true;
    q.push(root);

    while (!q.empty()) {
        int node = q.front(); q.pop();
        cout << node << " "; // process node

        for (int child : tree[node]) {
            if (!visited[child]) {
                visited[child] = true;
                q.push(child);
            }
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

    bfs(0, tree); // start BFS from root
    cout << "\n";
    return 0;
}

