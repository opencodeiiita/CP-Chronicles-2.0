#include <iostream>
#include <numeric>
using namespace std;
constexpr long long MOD = 1000000007;

long long power(long long x, int e) {
    long long result = 1;
    while (e) {
        if (e & 1) result = result * x % MOD;
        x = x * x % MOD;
        e >>= 1;
    }
    return result;
}

// Burnside's lemma averages fixed colourings over all rotations.
// A shift by s has gcd(n,s) cycles, each independently assigned one colour.
// Time O(n log n + log MOD), space O(1).
int main() {
    int n, m;
    cin >> n >> m;
    long long total = 0;
    for (int shift = 0; shift < n; ++shift)
        total = (total + power(m, gcd(n, shift))) % MOD;
    cout << total * power(n, MOD - 2) % MOD << '\n';
}
