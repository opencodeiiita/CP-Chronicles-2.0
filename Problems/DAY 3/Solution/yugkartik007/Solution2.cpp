#include <bits/stdc++.h>
using namespace std;

// Problem: Maximum Subsequence (Codeforces 888E)
// Approach:
//   Meet in the middle over the residue of the chosen subsequence's sum
//   modulo m (the empty subsequence is allowed, so 0 is always reachable).
//   Split the array into two halves of at most 18 elements and enumerate
//   every subset sum modulo m of each half (<= 2^18 residues each). For
//   every residue r1 of the first half, the best partner in the second half
//   is the largest residue <= m - 1 - r1 (giving sum < m), or, if none
//   exists, the overall largest residue (letting the combined sum wrap
//   past m). Sort the second half's residues once and binary search.
// Time Complexity:  O(2^(n/2) * n/2)  enumerations + sorting
// Space Complexity: O(2^(n/2))
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long m;
    cin >> n >> m;
    vector<long long> a(n);
    for (auto &v : a) cin >> v;

    int n1 = n / 2, n2 = n - n1;

    vector<long long> resA, resB;
    resA.reserve(1 << n1);
    resB.reserve(1 << n2);

    for (int mask = 0; mask < (1 << n1); mask++) {
        long long s = 0;
        for (int i = 0; i < n1; i++)
            if (mask >> i & 1) s += a[i];
        resA.push_back(s % m);
    }
    for (int mask = 0; mask < (1 << n2); mask++) {
        long long s = 0;
        for (int i = 0; i < n2; i++)
            if (mask >> i & 1) s += a[n1 + i];
        resB.push_back(s % m);
    }

    sort(resB.begin(), resB.end());

    long long ans = 0;
    for (long long r1 : resA) {
        // Largest combined residue without wrapping past m:
        long long need = m - 1 - r1;
        auto it = upper_bound(resB.begin(), resB.end(), need);
        if (it != resB.begin()) ans = max(ans, r1 + *(prev(it)));
        // Or wrap around and take the overall largest residue:
        ans = max(ans, (r1 + resB.back()) % m);
    }
    cout << ans << '\n';
    return 0;
}
