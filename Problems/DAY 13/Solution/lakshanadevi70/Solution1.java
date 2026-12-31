class Solution {

    public int countArrangement(int n) {
        int total = 1 << n;

        int[] dp = new int[total];
        dp[0] = 1;

        for (int mask = 0; mask < total; mask++) {

            int position = Integer.bitCount(mask) + 1;

            for (int num = 1; num <= n; num++) {

                int bit = 1 << (num - 1);

                if ((mask & bit) == 0 &&
                    (num % position == 0 || position % num == 0)) {

                    dp[mask | bit] += dp[mask];
                }
            }
        }

        return dp[total - 1];
    }
}

/*
Approach:
Use Bitmask Dynamic Programming.
Each bit represents whether a number has been selected.
The current position is calculated using the number of selected elements.
A number can be placed if it is divisible by the position
or the position is divisible by the number.

Time Complexity: O(n * 2^n)
Space Complexity: O(2^n)
*/