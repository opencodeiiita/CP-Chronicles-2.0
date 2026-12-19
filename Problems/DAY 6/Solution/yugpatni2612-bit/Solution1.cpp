// Approach:
// Root the tree at vertex 1. An apple starting at vertex u can fall from any
// leaf node inside the subtree of u. Using a single DFS from node 1, compute
// leaves[u] = number of leaf nodes in the subtree of u.
// Since the two apples move independently, for each query (x, y), the total
// number of ordered pairs (a, b) from which they can fall is:
//     leaves[x] * leaves[y]
//
// Time Complexity: O(n + q) per test case
// Space Complexity: O(n) per test case

#include <iostream>
#include <vector>

using namespace std;

void dfs(int u, int parent, const vector<vector<int>>& adj, vector<long long>& leaves) {
    int children = 0;
    for (int i = 0; i < (int)adj[u].size(); i++) {
        int v = adj[u][i];
        if (v == parent) {
            continue;
        }
        children++;
        dfs(v, u, adj, leaves);
        leaves[u] += leaves[v];
    }
    if (children == 0) {
        leaves[u] = 1;
    }
}

void solve() {
    int n;
    cin >> n;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<long long> leaves(n + 1, 0);
    dfs(1, 0, adj, leaves);

    int q;
    cin >> q;
    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << leaves[x] * leaves[y] << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
