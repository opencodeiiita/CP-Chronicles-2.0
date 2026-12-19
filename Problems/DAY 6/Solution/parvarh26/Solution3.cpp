// Approach:
// Build a BFS ordering from root 1 and evaluate subtrees bottom-up.
// Each leaf starts with interval [a[u], a[u]]. For an internal node u, its children's
// leaf-label intervals must form contiguous, non-overlapping ranges when sorted and must
// match a cyclic rotation of the original child order (because child order can only be rotated
// or preserved consistently at u). Propagate [min_l, max_r] upward and verify dp[1] == [1, k].
//
// Time Complexity: O(n log n) per test case (sorting child intervals)
// Space Complexity: O(n)

#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<vector<int>> adj(n + 1);

    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        adj[p].push_back(i);
    }

    vector<int> a(n + 1);
    int k = 0;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        k = max(k, a[i]);
    }

    if (n == 1) {
        cout << "YES\n";
        return;
    }

    vector<int> order;
    order.reserve(n);

    order.push_back(1);

    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : adj[u]) {
            order.push_back(v);
        }
    }

    vector<pair<int, int>> dp(n + 1);
    bool ok = true;

    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];

        if (adj[u].empty()) {
            dp[u] = {a[u], a[u]};
            continue;
        }

        vector<pair<int, int>> segs;

        for (int v : adj[u]) {
            segs.push_back(dp[v]);
        }

        vector<pair<int, int>> sorted = segs;
        sort(sorted.begin(), sorted.end());

        for (int j = 0; j + 1 < (int)sorted.size(); j++) {
            if (sorted[j].second + 1 != sorted[j + 1].first) {
                ok = false;
                break;
            }
        }

        if (!ok) break;

        int start = -1;

        for (int j = 0; j < (int)segs.size(); j++) {
            if (segs[j] == sorted[0]) {
                start = j;
                break;
            }
        }

        for (int j = 0; j < (int)segs.size(); j++) {
            if (segs[(start + j) % segs.size()] != sorted[j]) {
                ok = false;
                break;
            }
        }

        if (!ok) break;

        dp[u] = {sorted.front().first, sorted.back().second};
    }

    if (ok && dp[1] == make_pair(1, k)) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
