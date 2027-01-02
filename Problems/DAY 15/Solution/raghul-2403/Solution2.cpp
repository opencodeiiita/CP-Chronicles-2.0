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

    // Approach: Every shorter border is a border of the longest one.
    // Follow the prefix links, then print the chain in increasing order.
    // Time: O(n). Extra space: O(n).
    string s;
    cin >> s;
    const auto pi = prefixFunction(s);
    vector<int> borders;
    for (int len = pi.back(); len > 0; len = pi[len - 1]) {
        borders.push_back(len);
    }
    for (auto it = borders.rbegin(); it != borders.rend(); ++it) {
        if (it != borders.rbegin()) cout << ' ';
        cout << *it;
    }
    cout << '\n';
}
