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

    // Approach: p is a period iff the suffix starting at p equals the
    // prefix of length n - p. This also allows a partial final repetition.
    // Descending border lengths give ascending periods. The empty border
    // accounts for the full length n.
    // Time: O(n). Extra space: O(n).
    string s;
    cin >> s;
    const int n = s.size();
    const auto pi = prefixFunction(s);
    for (int len = pi.back(); len > 0; len = pi[len - 1]) {
        cout << n - len << ' ';
    }
    cout << n << '\n';
}
