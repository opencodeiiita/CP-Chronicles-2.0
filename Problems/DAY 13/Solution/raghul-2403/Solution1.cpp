#include <vector>
using namespace std;

// dp[mask] counts valid prefixes using exactly the selected numbers.
// Append each unused number compatible with the next 1-based position.
// Time O(n * 2^n), space O(2^n).
class Solution {
public:
    int countArrangement(int n) {
        vector<int> dp(1 << n);
        dp[0] = 1;
        for (int mask = 0; mask < (1 << n); ++mask) {
            int pos = __builtin_popcount(mask) + 1;
            for (int x = 1; x <= n; ++x) {
                int bit = 1 << (x - 1);
                if (!(mask & bit) && (x % pos == 0 || pos % x == 0))
                    dp[mask | bit] += dp[mask];
            }
        }
        return dp.back();
    }
};
