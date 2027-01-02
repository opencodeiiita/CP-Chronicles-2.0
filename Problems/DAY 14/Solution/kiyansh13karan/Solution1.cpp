// Problem: CSES 2064 - Bracket Sequences I
// Link: https://cses.fi/problemset/task/2064
//
// Approach:
// A valid bracket sequence of length n requires n / 2 opening brackets and
// n / 2 closing brackets. If n is odd, no valid sequence exists, so the
// answer is 0. For even n = 2k, the count of valid bracket sequences is the
// k-th Catalan number:
//   C(k) = (2k)! / (k! * k! * (k + 1)) mod (10^9 + 7).
// We compute n! and k! in a single pass modulo 10^9 + 7, then multiply n! by
// the modular inverse of (k! * k! * (k + 1)) via Fermat's Little Theorem.
//
// Time Complexity: O(n + log(MOD))
// Space Complexity: O(1)

#include <iostream>

using namespace std;

const long long MOD = 1000000007LL;

long long modPow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) {
            result = (result * base) % MOD;
        }
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    if (n % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }

    int k = n / 2;
    long long factN = 1;
    long long factK = 1;
    for (int i = 1; i <= n; ++i) {
        factN = (factN * i) % MOD;
        if (i == k) {
            factK = factN;
        }
    }

    long long denom = (factK * factK) % MOD;
    denom = (denom * (k + 1)) % MOD;

    long long ans = (factN * modPow(denom, MOD - 2)) % MOD;
    cout << ans << '\n';
    return 0;
}
