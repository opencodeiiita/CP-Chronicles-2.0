#include <bits/stdc++.h>
using namespace std;

// Problem: Meet in the Middle (CSES 1628)
// Approach:
//   n <= 40 makes 2^40 subsets infeasible, so split the array into two
//   halves of at most 20 elements. Enumerate every subset sum of each half
//   (<= 2^20 sums each), sort the second half's sums, and for every sum s1
//   of the first half count the sums s2 of the second half with
//   s1 + s2 == x using lower_bound / upper_bound. The empty subset of each
//   half is included (mask 0), so subsets taken entirely from one half are
//   also counted.
// Time Complexity:  O(2^(n/2) * (n/2)) enumerations + sorting
// Space Complexity: O(2^(n/2))
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    vector<long long> t(n);
    for (auto &v : t) cin >> v;

    int n1 = n / 2, n2 = n - n1;

    vector<long long> sumsA, sumsB;
    sumsA.reserve(1 << n1);
    sumsB.reserve(1 << n2);

    for (int mask = 0; mask < (1 << n1); mask++) {
        long long s = 0;
        for (int i = 0; i < n1; i++)
            if (mask >> i & 1) s += t[i];
        sumsA.push_back(s);
    }
    for (int mask = 0; mask < (1 << n2); mask++) {
        long long s = 0;
        for (int i = 0; i < n2; i++)
            if (mask >> i & 1) s += t[n1 + i];
        sumsB.push_back(s);
    }

    sort(sumsB.begin(), sumsB.end());

    long long ans = 0;
    for (long long s : sumsA) {
        auto lo = lower_bound(sumsB.begin(), sumsB.end(), x - s);
        auto hi = upper_bound(sumsB.begin(), sumsB.end(), x - s);
        ans += hi - lo;
    }
    cout << ans << '\n';
    return 0;
}
