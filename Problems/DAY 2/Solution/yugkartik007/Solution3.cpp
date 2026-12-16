#include <bits/stdc++.h>
using namespace std;

// Problem: Me When Median Problem (Codeforces 2229D)
// Approach:
//   Binary search on the answer v. Classify each column i = (a_i, b_i):
//     - "good"  if both values are >= v,
//     - "half"  if exactly one value is >= v,
//     - "bad"   if both values are < v.
//   One operation merges adjacent columns i, i+1 keeping the two middle
//   values of the 4-element multiset (s2 -> a, s3 -> b). Combining two
//   columns with g good values among them (g in 0..2):
//     good + anything >= good          (a good column can only improve,
//                                       never destroy, the "goodness")
//     good + half  -> at least half
//     half + half  -> at least half    (>= 2 of 4 values >= v)
//     good + bad   -> at least half
//     bad  + bad   -> at least half    (the 2 largest of 4 values survive,
//                                       so at most the "badness" halves)
//   So bad runs can be shrunk/eliminated but never created by merging, while
//   good columns are permanent. Each maximal run of bad columns (half
//   columns are transparent to runs) must be "paid for" by spending one good
//   column, which the good column survives. Hence a final column with
//   min(a_1, b_1) >= v exists iff
//         (#good columns) > (#maximal runs of bad columns).
//   This feasibility is monotone in v, so binary search the largest v.
// Time Complexity:  O(n log n)  per test case
// Space Complexity: O(n)
void solve() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (auto &v : a) cin >> v;
    for (auto &v : b) cin >> v;

    auto feasible = [&](int v) {
        long long good = 0, badRuns = 0;
        int prev = -1; // -1 = none yet, 1 = good (or half), 0 = bad
        for (int i = 0; i < n; i++) {
            int t = (a[i] >= v) + (b[i] >= v);
            if (t == 1) continue;      // half columns are transparent to runs
            if (t == 2) { good++; prev = 1; }
            else { if (prev != 0) badRuns++; prev = 0; }
        }
        return good > badRuns;
    };

    int lo = 0, hi = 2 * n; // values are in [1, 2n]
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (feasible(mid)) lo = mid;
        else hi = mid - 1;
    }
    cout << lo << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
