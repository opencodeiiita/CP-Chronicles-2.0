#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

// For each subset minimize (rides, load on last ride) lexicographically.
// Trying every possible last passenger covers every boarding order.
// Time O(n * 2^n), space O(2^n).
int main() {
    int n, limit;
    cin >> n >> limit;
    vector<int> weight(n);
    for (int &w : weight) cin >> w;
    vector<pair<int, int>> best(1 << n, {n + 1, 0});
    best[0] = {1, 0};
    for (int mask = 1; mask < (1 << n); ++mask) {
        for (int bits = mask; bits; bits &= bits - 1) {
            int i = __builtin_ctz(bits);
            auto [rides, load] = best[mask ^ (1 << i)];
            if (weight[i] > limit - load) {
                ++rides;
                load = 0;
            }
            best[mask] = min(best[mask], {rides, load + weight[i]});
        }
    }
    cout << best.back().first << '\n';
}
