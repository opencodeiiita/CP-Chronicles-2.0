// Problem: Codeforces 580D - Kefa and Dishes
// Link: https://codeforces.com/contest/580/problem/D
//
// Approach:
// Use Bitmask DP over the subset `mask` of dishes already eaten and the index
// `last` of the most recently eaten dish. Let `dp[mask * n + last]` store the
// maximum satisfaction achievable after eating the subset `mask` ending with
// dish `last`.
// Base cases: `dp[(1 << i) * n + i] = a[i]` for each dish `i`.
// For any state with `eaten < m` dishes, we transition to each unused dish
// `nxt` by adding `a[nxt] + bonus[last][nxt]`. Whenever `eaten == m`, we
// update the global maximum satisfaction.
//
// Time Complexity: O(n^2 * 2^n)
// Space Complexity: O(n * 2^n)

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    if (!(cin >> n >> m >> k)) {
        return 0;
    }

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<long long> bonus(static_cast<size_t>(n) * n, 0);
    for (int i = 0; i < k; ++i) {
        int x, y;
        long long c;
        cin >> x >> y >> c;
        bonus[static_cast<size_t>(x - 1) * n + (y - 1)] = c;
    }

    int totalMasks = 1 << n;
    vector<int> popCount(totalMasks, 0);
    vector<long long> dp(static_cast<size_t>(totalMasks) * n, -1);

    for (int i = 0; i < n; ++i) {
        dp[static_cast<size_t>(1 << i) * n + i] = a[i];
    }

    long long best = 0;
    for (int mask = 1; mask < totalMasks; ++mask) {
        popCount[mask] = popCount[mask >> 1] + (mask & 1);
        int eaten = popCount[mask];
        if (eaten > m) {
            continue;
        }

        size_t base = static_cast<size_t>(mask) * n;
        for (int last = 0; last < n; ++last) {
            long long cur = dp[base + last];
            if (cur < 0) {
                continue;
            }
            if (eaten == m) {
                best = max(best, cur);
                continue;
            }

            for (int nxt = 0; nxt < n; ++nxt) {
                if (mask & (1 << nxt)) {
                    continue;
                }
                size_t nextIdx = static_cast<size_t>(mask | (1 << nxt)) * n + nxt;
                long long candidate = cur + a[nxt] + bonus[static_cast<size_t>(last) * n + nxt];
                if (candidate > dp[nextIdx]) {
                    dp[nextIdx] = candidate;
                }
            }
        }
    }

    cout << best << '\n';
    return 0;
}
