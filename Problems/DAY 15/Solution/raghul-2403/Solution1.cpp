#include <iostream>
#include <string>
#include <vector>
using namespace std;

// pi[i] is the longest proper prefix of s[0..i] that is also its suffix.
vector<int> prefixFunction(const string& s) {
    vector<int> pi(s.size());
    for (int i = 1; i < static_cast<int>(s.size()); ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Approach: KMP tracks how much of the pattern matches the current suffix.
    // After a match, keep its longest border so overlapping matches count.
    // Time: O(n + m). Extra space: O(m) for the pattern's prefix table.
    string text, pattern;
    cin >> text >> pattern;
    const auto pi = prefixFunction(pattern);
    const int m = pattern.size();
    int matched = 0, count = 0;
    for (char c : text) {
        while (matched > 0 && pattern[matched] != c) matched = pi[matched - 1];
        if (pattern[matched] == c) ++matched;
        if (matched == m) {
            ++count;
            matched = pi[m - 1];
        }
    }
    cout << count << '\n';
}
