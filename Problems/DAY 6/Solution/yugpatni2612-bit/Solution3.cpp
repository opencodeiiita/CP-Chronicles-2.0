// Approach:
// Cyclic shifts of children always keep every subtree's leaves contiguous.
// For the leaf sequence to become strictly increasing (1..k), every node u must satisfy:
//   1. The leaf values in u's subtree form a contiguous range:
//      mx[u] - mn[u] + 1 == leaf_cnt[u].
//   2. Considering u's children in increasing index order as a cyclic array of their
//      minimum leaf values (mn), there is at most 1 cyclic drop where
//      mn[c[i]] > mn[c[(i + 1) % m]]. Only then can a cyclic shift sort them.
//
// Since p_i is not guaranteed to be < i, we traverse the tree iteratively from
// root 1 using a queue/order array and process nodes bottom-up in reverse order.
//
// Time Complexity: O(n) per test case
// Space Complexity: O(n) per test case

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<vector<int>> children(n + 1);
    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        children[p].push_back(i);
    }

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    // Build BFS order starting from root 1 so children are always processed after parent
    vector<int> order;
    order.reserve(n);
    order.push_back(1);
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int j = 0; j < (int)children[u].size(); j++) {
            order.push_back(children[u][j]);
        }
    }

    vector<int> mn(n + 1, 0);
    vector<int> mx(n + 1, 0);
    vector<int> leaf_cnt(n + 1, 0);
    bool possible = true;

    // Process bottom-up
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        int m = (int)children[u].size();

        if (m == 0) {
            // Leaf node
            mn[u] = a[u];
            mx[u] = a[u];
            leaf_cnt[u] = 1;
            continue;
        }

        int cur_mn = n + 1;
        int cur_mx = 0;
        int cur_cnt = 0;
        for (int i = 0; i < m; i++) {
            int c = children[u][i];
            if (mn[c] < cur_mn) cur_mn = mn[c];
            if (mx[c] > cur_mx) cur_mx = mx[c];
            cur_cnt += leaf_cnt[c];
        }

        mn[u] = cur_mn;
        mx[u] = cur_mx;
        leaf_cnt[u] = cur_cnt;

        // Condition 1: subtree leaves must form a contiguous range
        if (mx[u] - mn[u] + 1 != leaf_cnt[u]) {
            possible = false;
            break;
        }

        // Condition 2: cyclic order of children (by index) can have at most 1 drop in mn
        int drops = 0;
        for (int i = 0; i < m; i++) {
            int c1 = children[u][i];
            int c2 = children[u][(i + 1) % m];
            if (mn[c1] > mn[c2]) {
                drops++;
            }
        }
        if (drops > 1) {
            possible = false;
            break;
        }
    }

    if (possible) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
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
