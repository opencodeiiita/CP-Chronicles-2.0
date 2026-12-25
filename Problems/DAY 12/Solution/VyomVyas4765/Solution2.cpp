#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Edge {
    int to;
    long long cost;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<vector<Edge>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }

    const long long INF = 1000000000000000000LL;
    const long long MOD = 1000000007;

    vector<long long> dist(n + 1, INF);
    vector<long long> ways(n + 1, 0);
    vector<int> minFlights(n + 1, 0);
    vector<int> maxFlights(n + 1, 0);

    dist[1] = 0;
    ways[1] = 1;

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    pq.push({0, 1});

    while (!pq.empty()) {
        long long d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) {
            continue;
        }

        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i].to;
            long long w = adj[u][i].cost;

            if (d + w < dist[v]) {
                dist[v] = d + w;
                ways[v] = ways[u];
                minFlights[v] = minFlights[u] + 1;
                maxFlights[v] = maxFlights[u] + 1;
                pq.push({dist[v], v});
            } else if (d + w == dist[v]) {
                ways[v] = (ways[v] + ways[u]) % MOD;
                if (minFlights[u] + 1 < minFlights[v]) {
                    minFlights[v] = minFlights[u] + 1;
                }
                if (maxFlights[u] + 1 > maxFlights[v]) {
                    maxFlights[v] = maxFlights[u] + 1;
                }
            }
        }
    }

    cout << dist[n] << " " << ways[n] << " " << minFlights[n] << " " << maxFlights[n] << "\n";
    return 0;
}
