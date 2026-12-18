#include <iomanip>
#include <iostream>
using namespace std;

// Problem: Archer (Codeforces 312B)
// Approach:
//   Let p = a/b (SmallR hits) and q = c/d (Zanoes hits). Both miss in one
//   round with probability r = (1 - p) * (1 - q). SmallR wins on round 1 with
//   prob p, round 2 with r*p, round 3 with r^2*p, etc. By the geometric series
//   formula, the total probability is p / (1 - r).
// Time Complexity:  O(1)
// Space Complexity: O(1)
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    double a, b, c, d;
    cin >> a >> b >> c >> d;

    double p = a / b;
    double q = c / d;
    double r = (1.0 - p) * (1.0 - q);
    double ans = p / (1.0 - r);

    cout << fixed << setprecision(12) << ans << '\n';
    return 0;
}
