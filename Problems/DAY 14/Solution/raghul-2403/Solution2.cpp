#include <iostream>
#include <vector>
using namespace std;

// Inclusion-exclusion over nonempty prime subsets. Successive divisions
// count common multiples without forming a potentially overflowing product.
// Time O(k * 2^k), space O(k).
int main() {
    long long n;
    int k;
    cin >> n >> k;
    vector<long long> primes(k);
    for (auto &p : primes) cin >> p;
    long long answer = 0;
    for (int mask = 1; mask < (1 << k); ++mask) {
        long long multiples = n;
        for (int bits = mask; bits && multiples; bits &= bits - 1)
            multiples /= primes[__builtin_ctz(bits)];
        answer += __builtin_parity(mask) ? multiples : -multiples;
    }
    cout << answer << '\n';
}
