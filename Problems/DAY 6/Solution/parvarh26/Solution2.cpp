// Approach: bottom-up pass tracking top-2 child heights h[p], h2[p]; answer = n + sum(h2[i]).
// Time: O(n), Space: O(n)

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<int> par(n + 1), h(n + 1), h2(n + 1);

    for (int i = 2; i <= n; i++) {
        cin >> par[i];
    }

    ll ans = n;

    for (int i = n; i >= 2; i--) {
        int p = par[i];
        int v = h[i] + 1;

        if (v > h[p]) {
            h2[p] = h[p];
            h[p] = v;
        } else if (v > h2[p]) {
            h2[p] = v;
        }
    }

    for (int i = 1; i <= n; i++) {
        ans += h2[i];
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
