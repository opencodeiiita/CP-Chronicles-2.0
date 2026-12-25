#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    constexpr long long INF = 4000000000000000000LL;
    constexpr int MOD = 1000000007;

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].emplace_back(b, c);
    }

    vector<long long> dist(n + 1, INF);
    vector<int> ways(n + 1, 0);
    vector<int> minFlights(n + 1, 0);
    vector<int> maxFlights(n + 1, 0);

    using State = pair<long long, int>;
    priority_queue<State, vector<State>, greater<State>> pq;

    dist[1] = 0;
    ways[1] = 1;
    pq.emplace(0, 1);

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) {
            continue;
        }
        for (const auto& [v, w] : adj[u]) {
            long long nd = d + w;
            if (nd < dist[v]) {
                dist[v] = nd;
                ways[v] = ways[u];
                minFlights[v] = minFlights[u] + 1;
                maxFlights[v] = maxFlights[u] + 1;
                pq.emplace(nd, v);
            } else if (nd == dist[v]) {
                ways[v] += ways[u];
                if (ways[v] >= MOD) {
                    ways[v] -= MOD;
                }
                minFlights[v] = min(minFlights[v], minFlights[u] + 1);
                maxFlights[v] = max(maxFlights[v], maxFlights[u] + 1);
            }
        }
    }

    cout << dist[n] << ' ' << ways[n] << ' ' << minFlights[n] << ' ' << maxFlights[n] << '\n';
    return 0;
}
