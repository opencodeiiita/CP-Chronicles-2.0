#include <bits/stdc++.h>
using namespace std;

// Problem: Vanya and Lanterns (Codeforces 492B)
// Approach:
//   Sort the lantern coordinates. A lantern at position p lights the
//   interval [p - r, p + r]. To cover the whole street [0, l]:
//     - the left end needs r >= a[0] - 0,
//     - the right end needs r >= l - a[n-1],
//     - every internal gap between neighbours needs r >= gap / 2,
//       because the two lanterns at the gap ends cover it when each reaches
//       halfway across.
//   The minimum feasible radius is the maximum of these requirements, and
//   any larger radius also works, so it is exactly the answer.
// Time Complexity:  O(n log n)  (sorting dominates)
// Space Complexity: O(n)
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long l;
    cin >> n >> l;
    vector<long long> a(n);
    for (auto &v : a) cin >> v;

    sort(a.begin(), a.end());

    double r = max<double>(a[0], l - a[n - 1]);
    for (int i = 1; i < n; i++)
        r = max(r, (a[i] - a[i - 1]) / 2.0);

    cout << fixed << setprecision(10) << r << '\n';
    return 0;
}
