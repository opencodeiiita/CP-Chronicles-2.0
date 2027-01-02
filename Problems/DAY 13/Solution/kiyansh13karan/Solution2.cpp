// Problem: CSES 1653 - Elevator Rides
// Link: https://cses.fi/problemset/task/1653
//
// Approach:
// Use Bitmask DP over subsets of people. For each bitmask `mask`, `dp[mask]`
// stores the lexicographically minimum pair `{rides, lastRideWeight}` needed
// to transport the subset `mask` of people, where `rides` is the number of
// elevator rides used so far and `lastRideWeight` is the total weight in the
// current (last) ride.
// Starting from `dp[0] = {1, 0}`, for every person `i` not yet in `mask`, we
// either fit person `i` into the current ride (if `lastRideWeight + w[i] <= x`)
// or start a new ride with `{rides + 1, w[i]}`.
//
// Time Complexity: O(n * 2^n)
// Space Complexity: O(2^n)

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    if (!(cin >> n >> x)) {
        return 0;
    }

    vector<long long> w(n);
    for (int i = 0; i < n; ++i) {
        cin >> w[i];
    }

    int totalMasks = 1 << n;
    vector<pair<int, long long>> dp(totalMasks, make_pair(n + 1, 0LL));
    dp[0] = make_pair(1, 0LL);

    for (int mask = 0; mask < totalMasks; ++mask) {
        int rides = dp[mask].first;
        long long curWeight = dp[mask].second;

        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                continue;
            }
            int nextMask = mask | (1 << i);
            pair<int, long long> candidate =
                (curWeight + w[i] <= x)
                    ? make_pair(rides, curWeight + w[i])
                    : make_pair(rides + 1, w[i]);
            if (candidate < dp[nextMask]) {
                dp[nextMask] = candidate;
            }
        }
    }

    cout << dp[totalMasks - 1].first << '\n';
    return 0;
}
