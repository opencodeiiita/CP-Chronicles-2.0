// Problem: CSES 2209 - Counting Necklaces
// Link: https://cses.fi/problemset/task/2209
//
// Approach:
// By Burnside's Lemma, the number of distinct necklaces up to cyclic rotation
// equals the average number of colorings fixed by each of the n rotations:
//   answer = (1 / n) * sum_{i = 0}^{n - 1} m^(gcd(i, n)) mod (10^9 + 7).
// Rotating by i positions partitions the n pearls into gcd(i, n) disjoint
// cycles; every pearl in a cycle must have the same color, giving m^(gcd(i, n))
// fixed colorings. Finally, multiply the sum by the modular inverse of n
// modulo 10^9 + 7 using Fermat's Little Theorem.
//
// Time Complexity: O(n log n)
// Space Complexity: O(1)

#include <iostream>

using namespace std;

const long long MOD = 1000000007LL;

long long gcdVal(long long a, long long b) {
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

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

    long long n, m;
    if (!(cin >> n >> m)) {
        return 0;
    }

    long long total = 0;
    for (long long i = 0; i < n; ++i) {
        long long cycles = gcdVal(i, n);
        total = (total + modPow(m, cycles)) % MOD;
    }

    long long ans = (total * modPow(n, MOD - 2)) % MOD;
    cout << ans << '\n';
    return 0;
}
