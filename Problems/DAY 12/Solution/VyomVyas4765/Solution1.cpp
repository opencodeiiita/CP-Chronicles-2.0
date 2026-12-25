#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1);
    vector<int> indeg(n + 1, 0);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        indeg[b]++;
    }

    const long long MOD = 1000000007;
    vector<long long> ways(n + 1, 0);
    ways[1] = 1;

    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0) {
            q.push(i);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i];
            ways[v] = (ways[v] + ways[u]) % MOD;
            indeg[v]--;
            if (indeg[v] == 0) {
                q.push(v);
            }
        }
    }

    cout << ways[n] << "\n";
    return 0;
}
