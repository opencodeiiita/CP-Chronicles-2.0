#include <iostream>
#include <utility>
#include <vector>
using namespace std;

// Problem: Segments Covering (Codeforces 2125D)
// Approach:
//   Every cell 1..m must be covered by exactly one segment, so the chosen
//   segments must partition [1, m] with no gaps or overlaps.
//   First multiply (1 - p_i/q_i) for all segments into `base`. Picking a
//   segment changes its factor to p_i/(q_i - p_i). Group segments by right
//   endpoint r and use DP: dp[r] = sum of dp[l - 1] * w over segments ending
//   at r. Final answer is base * dp[m] mod 998244353.
// Time Complexity:  O((n + m) log MOD)
// Space Complexity: O(n + m)
static constexpr long long MOD = 998244353;

long long modpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, long long>>> byR(m + 1);
    long long base = 1;

    for (int i = 0; i < n; i++) {
        int l, r;
        long long p, q;
        cin >> l >> r >> p >> q;

        long long notP = (q - p + MOD) % MOD;
        long long invQ = modpow(q, MOD - 2);
        long long invNotP = modpow(notP, MOD - 2);

        base = base * notP % MOD * invQ % MOD;
        long long w = p * invNotP % MOD;
        byR[r].push_back({l, w});
    }

    vector<long long> dp(m + 1, 0);
    dp[0] = 1;
    for (int r = 1; r <= m; r++) {
        for (auto &[l, w] : byR[r]) {
            dp[r] = (dp[r] + dp[l - 1] * w) % MOD;
        }
    }

    cout << base * dp[m] % MOD << '\n';
    return 0;
}
