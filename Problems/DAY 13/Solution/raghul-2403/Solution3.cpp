#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

// Keep the best satisfaction for each set of dishes and final dish.
// Only the last dish affects the directed bonus for the next choice.
// Time O(n^2 * 2^n), space O(n * 2^n).
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> value(n);
    for (int &v : value) cin >> v;
    vector<vector<int>> bonus(n, vector<int>(n));
    while (k--) {
        int x, y, c;
        cin >> x >> y >> c;
        bonus[x - 1][y - 1] = c;
    }
    int full = (1 << n) - 1;
    vector<long long> dp((full + 1) * n);
    for (int i = 0; i < n; ++i) dp[(1 << i) * n + i] = value[i];
    long long answer = 0;
    for (int mask = 1; mask <= full; ++mask) {
        int count = __builtin_popcount(mask);
        if (count > m) continue;
        for (int last = mask; last; last &= last - 1) {
            int i = __builtin_ctz(last);
            long long score = dp[mask * n + i];
            if (count == m) {
                answer = max(answer, score);
                continue;
            }
            for (int left = full ^ mask; left; left &= left - 1) {
                int j = __builtin_ctz(left);
                auto &next = dp[(mask | (1 << j)) * n + j];
                next = max(next, score + value[j] + bonus[i][j]);
            }
        }
    }
    cout << answer << '\n';
}
