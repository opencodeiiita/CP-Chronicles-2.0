// Problem: CSES 1733 - Finding Periods
// Print every p such that the string can be split into blocks of length p, with the
// last block possibly shorter, i.e. s[i] == s[i + p] for every valid i.
//
// Approach
// A length p is a period exactly when the suffix starting at p matches the prefix of
// the string for its whole length, which is the same statement as z[p] >= n - p.
// Run the Z-algorithm once, where z[i] is the length of the longest common prefix of
// the string and its suffix starting at i, then test each p in increasing order.
// p = n always qualifies, because the whole string is a single block.
//
// Time complexity:  O(n)
// Space complexity: O(n) for the Z array.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();

    vector<int> z(n, 0);
    int l = 0, r = 0;  // current right-most Z-box [l, r)
    for (int i = 1; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }

    bool first = true;
    for (int p = 1; p <= n; p++) {
        bool isPeriod = (p == n) || (z[p] >= n - p);
        if (isPeriod) {
            if (!first) cout << ' ';
            cout << p;
            first = false;
        }
    }
    cout << '\n';
    return 0;
}
