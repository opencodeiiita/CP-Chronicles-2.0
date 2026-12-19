// Approach:
// Convert each segment's probability p_i / q_i mod 998244353 using modular inverse.
// Let pref[i] be the product of (1 - prob) across all segments ending at or before i.
// Any valid covering ending at i extends some prefix [1, l - 1] via a segment [l, i],
// multiplied by the probability that all other segments ending in [l, i] are NOT chosen:
//   dp[i] += dp[l - 1] * (pref[i] / pref[l - 1]) / (1 - prob) * prob.
//
// Time Complexity: O(n log MOD + m)
// Space Complexity: O(n + m)

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 998244353;

ll modpow(ll a, ll b) {
    ll res = 1;
    while (b) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

ll inv(ll x) {
    return modpow(x, MOD - 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, ll>>> seg(m + 1);
    vector<ll> pref(m + 1, 1);

    for (int i = 0; i < n; i++) {
        int l, r;
        ll p, q;
        cin >> l >> r >> p >> q;

        ll prob = p * inv(q) % MOD;
        seg[r].push_back({l - 1, prob});
    }

    for (int i = 1; i <= m; i++) {
        ll cur = 1;

        for (auto [l, p] : seg[i]) {
            cur = cur * (1 - p + MOD) % MOD;
        }

        pref[i] = pref[i - 1] * cur % MOD;
    }

    vector<ll> dp(m + 1, 0);
    dp[0] = 1;

    for (int i = 1; i <= m; i++) {
        for (auto [l, p] : seg[i]) {
            ll cur = pref[i] * inv(pref[l]) % MOD;
            cur = cur * inv((1 - p + MOD) % MOD) % MOD;
            cur = cur * p % MOD;

            dp[i] = (dp[i] + dp[l] * cur) % MOD;
        }
    }

    cout << dp[m] << '\n';

    return 0;
}
