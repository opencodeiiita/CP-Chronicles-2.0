// Approach:
// Group all cyclic shift start positions k by their first character s[k].
// For each first character c, try every offset d in [0, n - 1] and count how many
// shifts starting with c produce a unique character s[(k + d) % n] at offset d.
// Vasya picks the optimal d per starting character c, so the overall probability
// is the sum over all c of max_d unique_count(c, d) divided by n.
//
// Time Complexity: O(n^2) since sum of group sizes is n
// Space Complexity: O(n)

#include <algorithm>
#include <array>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;
    int n = static_cast<int>(s.size());

    array<vector<int>, 26> pos;
    for (int i = 0; i < n; ++i) {
        pos[s[i] - 'a'].push_back(i);
    }

    int total_unique = 0;
    for (int c = 0; c < 26; ++c) {
        if (pos[c].empty()) continue;
        int best = 0;
        for (int d = 0; d < n; ++d) {
            int freq[26] = {0};
            for (int start : pos[c]) {
                int ch = s[(start + d) % n] - 'a';
                freq[ch]++;
            }
            int uniq = 0;
            for (int x = 0; x < 26; ++x) {
                if (freq[x] == 1) uniq++;
            }
            best = max(best, uniq);
        }
        total_unique += best;
    }

    cout << fixed << setprecision(12) << static_cast<double>(total_unique) / n << '\n';
    return 0;
}
