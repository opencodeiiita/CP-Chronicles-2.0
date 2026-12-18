#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

// Problem: Elections (Codeforces 1978D)
// Approach:
//   Find who wins with no exclusions (candidate 0 starts with a[0] + c votes):
//   - For that winner, the answer is 0.
//   - For any other candidate i, they need the undecided votes to win, so we
//     must exclude all candidates before i (i exclusions), giving i a total
//     of c + a[0] + ... + a[i] votes. If that beats/ties everyone after i,
//     answer is i; otherwise exclude the biggest candidate after i too (i + 1).
// Time Complexity:  O(n) per test case
// Space Complexity: O(n)
void solve() {
    int n;
    long long c;
    cin >> n >> c;
    vector<long long> a(n);
    for (auto &v : a) cin >> v;

    int win0 = 0;
    long long bestVotes = a[0] + c;
    for (int i = 1; i < n; i++) {
        if (a[i] > bestVotes) {
            bestVotes = a[i];
            win0 = i;
        }
    }

    vector<long long> sufMax(n + 1, 0);
    for (int i = n - 1; i >= 0; i--) {
        sufMax[i] = max(sufMax[i + 1], a[i]);
    }

    long long pref = c;
    for (int i = 0; i < n; i++) {
        pref += a[i];
        int ans;
        if (i == win0) {
            ans = 0;
        } else if (pref >= sufMax[i + 1]) {
            ans = i;
        } else {
            ans = i + 1;
        }
        cout << ans << " \n"[i + 1 == n];
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
