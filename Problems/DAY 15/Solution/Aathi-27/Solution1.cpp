// Problem: CSES 1753 - String Matching
// Count how many times the pattern occurs in the text (overlapping matches count).
//
// Approach
// Build the string pattern + '#' + text and run the Z-algorithm on it. Z[i] is the
// length of the longest common prefix of that string and its suffix starting at i.
// A match of the whole pattern ends at position i when Z[i] equals the pattern
// length; the '#' separator is not present in either input, so no match can ever
// run across the boundary.
//
// Time complexity:  O(n + m) where n is the text length and m the pattern length.
// Space complexity: O(n + m) for the joined string and its Z array.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string text, pattern;
    if (!(cin >> text >> pattern)) return 0;

    int n = (int)text.size(), m = (int)pattern.size();

    // s = pattern + '#' + text, with a separator that cannot occur in the input.
    string s;
    s.reserve(m + 1 + n);
    s += pattern;
    s += '#';
    s += text;

    int len = (int)s.size();
    vector<int> z(len, 0);
    int l = 0, r = 0;  // current right-most Z-box [l, r)
    for (int i = 1; i < len; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < len && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }

    long long count = 0;
    for (int i = m + 1; i < len; i++)
        if (z[i] == m) count++;

    cout << count << '\n';
    return 0;
}
