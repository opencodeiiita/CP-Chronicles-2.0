// Problem: CSES 2185 - Prime Multiples
// Link: https://cses.fi/problemset/task/2185
//
// Approach:
// Count integers in [1, n] divisible by at least one of the k distinct
// primes using the Inclusion-Exclusion Principle via DFS over non-empty
// subsets of primes. For a subset of size `cnt` with product `prod`:
//   - if `cnt` is odd, add `n / prod`
//   - if `cnt` is even, subtract `n / prod`
// Sorting the primes in ascending order lets us break immediately whenever
// `prod > n / primes[i]`, preventing 64-bit overflow and pruning all larger
// products that would contribute 0.
//
// Time Complexity: O(2^k) worst-case (substantially faster in practice with pruning)
// Space Complexity: O(k)

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

void dfs(int startIdx, long long prod, int count, long long n,
         const vector<long long>& primes, long long& ans) {
    int k = static_cast<int>(primes.size());
    for (int i = startIdx; i < k; ++i) {
        if (prod > n / primes[i]) {
            break;
        }
        long long nextProd = prod * primes[i];
        int nextCount = count + 1;
        if (nextCount & 1) {
            ans += n / nextProd;
        } else {
            ans -= n / nextProd;
        }
        dfs(i + 1, nextProd, nextCount, n, primes, ans);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    int k;
    if (!(cin >> n >> k)) {
        return 0;
    }

    vector<long long> primes(k);
    for (int i = 0; i < k; ++i) {
        cin >> primes[i];
    }

    sort(primes.begin(), primes.end());

    long long ans = 0;
    dfs(0, 1LL, 0, n, primes, ans);

    cout << ans << '\n';
    return 0;
}
