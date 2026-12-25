// Approach: Binary lifting by precomputing 2^j-th teleporter destination for each planet to answer each k-step query in logarithmic time.
// Time Complexity: O((n + q) log K) where K = 10^9 (log2(10^9) < 30)
// Space Complexity: O(n log K)

#include <iostream>

using namespace std;

const int MAXLOG = 30;
int up[MAXLOG][200005];

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    for (int i = 1; i <= n; ++i) {
        cin >> up[0][i];
    }

    for (int j = 1; j < MAXLOG; ++j) {
        for (int i = 1; i <= n; ++i) {
            up[j][i] = up[j - 1][up[j - 1][i]];
        }
    }

    while (q--) {
        int x, k;
        cin >> x >> k;
        for (int j = 0; j < MAXLOG; ++j) {
            if (k & (1 << j)) {
                x = up[j][x];
            }
        }
        cout << x << "\n";
    }

    return 0;
}