// Problem: LeetCode 526 - Beautiful Arrangement
// Link: https://leetcode.com/problems/beautiful-arrangement/description/
//
// Approach:
// Use bottom-up Bitmask DP over the subset of integers from 1..n already placed.
// If `mask` has `k` bits set, then the next 1-indexed position to fill is
// `pos = k + 1`. For every unused number `num` (1 <= num <= n) that satisfies
// `num % pos == 0 || pos % num == 0`, we transition from `mask` to
// `mask | (1 << (num - 1))` by adding `dp[mask]`.
//
// Time Complexity: O(n * 2^n)
// Space Complexity: O(2^n)

#include <vector>

using namespace std;

class Solution {
public:
    int countArrangement(int n) {
        int totalMasks = 1 << n;
        vector<int> dp(totalMasks, 0);
        vector<int> popCount(totalMasks, 0);
        dp[0] = 1;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (mask > 0) {
                popCount[mask] = popCount[mask >> 1] + (mask & 1);
            }
            if (dp[mask] == 0) {
                continue;
            }

            int pos = popCount[mask] + 1;
            for (int num = 1; num <= n; ++num) {
                int bit = 1 << (num - 1);
                if (mask & bit) {
                    continue;
                }
                if (num % pos == 0 || pos % num == 0) {
                    dp[mask | bit] += dp[mask];
                }
            }
        }

        return dp[totalMasks - 1];
    }
};
