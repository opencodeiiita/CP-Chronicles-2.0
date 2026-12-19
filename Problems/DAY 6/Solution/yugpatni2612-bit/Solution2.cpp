// Approach:
// Each guild (v, h) is the set of nodes in the subtree of v at distance h from v.
// Every vertex v contributes 1 unique guild for h = 0 ({v} itself).
// For h >= 1, a guild (v, h) is unique (not already formed by a single child's
// subtree) if and only if at least two distinct children of v have nodes at
// distance h - 1 from them.
//
// In a tree, if we compute height[u] = maximum distance from u to a leaf in its
// subtree, then at least two children of v reach depth h - 1 precisely for
// 1 <= h <= second_max_height + 1, where second_max_height is the second largest
// height among the children of v (with each child contributing height[c] + 1 as
// its distance reach from v).
//
// Since p_i < i is given in the input, nodes are already in topological order,
// so we can compute heights bottom-up in a single reverse loop (no recursion stack risk).
//
// Time Complexity: O(n) per test case
// Space Complexity: O(n) per test case

#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> parent(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        cin >> parent[i];
    }

    vector<int> max1(n + 1, 0);
    vector<int> max2(n + 1, 0);
    vector<int> child_count(n + 1, 0);

    // Since p_i < i, iterating backwards processes every child before its parent.
    for (int i = n; i >= 2; i--) {
        int p = parent[i];
        int reach = max1[i] + 1;
        child_count[p]++;
        if (reach >= max1[p]) {
            max2[p] = max1[p];
            max1[p] = reach;
        } else if (reach > max2[p]) {
            max2[p] = reach;
        }
    }

    long long ans = n; // All single-vertex guilds (h = 0)
    for (int i = 1; i <= n; i++) {
        if (child_count[i] >= 2) {
            ans += max2[i];
        }
    }

    cout << ans << '\n';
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
