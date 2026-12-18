#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Problem: Game with String (Codeforces 930B)
// Approach:
//   Group all starting positions 0..n-1 by their first letter. After seeing
//   the first letter, Vasya picks one offset d (1..n-1) to check next. The
//   shifts that he can uniquely identify are those whose letter at offset d
//   appears only once in that group. Take the best d for each first letter,
//   sum the winning shifts, and divide by n.
// Time Complexity:  O(n^2)
// Space Complexity: O(n)
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();

    vector<int> pos[26];
    for (int i = 0; i < n; i++) {
        pos[s[i] - 'a'].push_back(i);
    }

    int totalWin = 0;
    for (int c = 0; c < 26; c++) {
        if (pos[c].empty()) continue;
        int best = 0;
        for (int d = 1; d < n; d++) {
            int cnt[26] = {};
            for (int idx : pos[c]) {
                cnt[s[(idx + d) % n] - 'a']++;
            }
            int uniq = 0;
            for (int ch = 0; ch < 26; ch++) {
                if (cnt[ch] == 1) uniq++;
            }
            best = max(best, uniq);
        }
        totalWin += best;
    }

    cout << fixed << setprecision(12) << (double)totalWin / n << '\n';
    return 0;
}
