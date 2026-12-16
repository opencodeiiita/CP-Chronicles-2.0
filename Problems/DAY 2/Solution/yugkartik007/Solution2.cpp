#include <bits/stdc++.h>
using namespace std;

// Problem: khba Loves to Sleep! (Codeforces 2167E)
// Approach:
//   Binary search on d = the time (distance) at which the first friend
//   arrives at a teleport. A value d is achievable iff we can place k
//   distinct teleports in [0, x] such that no teleport lies strictly
//   within distance d of any friend (a friend walks to the *nearest*
//   teleport, so the first arrival time is the minimum friend-to-teleport
//   distance; maximising it means every teleport must keep distance >= d
//   from every friend).
//   For a fixed d, a friend at a forbids the open interval (a-d, a+d).
//   Scanning sorted friends, we count (or greedily collect) the integer
//   positions of [0, x] that are not forbidden; d is feasible iff at least
//   k such positions exist. The answer is the largest feasible d, then we
//   reconstruct k teleport positions for it.
// Time Complexity:  O((n log n) + (n + k) * log x)  per test case
// Space Complexity: O(n + k)
void solve() {
    int n, k;
    long long x;
    cin >> n >> k >> x;
    vector<long long> a(n);
    for (auto &v : a) cin >> v;
    sort(a.begin(), a.end());

    // Count integer positions in [0, x] whose distance to every friend is >= d.
    auto countFree = [&](long long d) -> long long {
        long long cur = 0, cnt = 0; // cur = next candidate position
        for (int i = 0; i < n; i++) {
            long long lo = max(0LL, a[i] - d + 1); // first forbidden position
            long long hi = min(x, a[i] + d - 1);   // last forbidden position
            if (lo > cur) cnt += lo - cur;         // free stretch before this friend
            if (hi + 1 > cur) cur = hi + 1;
            if (cur > x) break;
        }
        if (cur <= x) cnt += x - cur + 1;
        return cnt;
    };

    long long lo = 0, hi = x + 1; // invariant: lo feasible, hi infeasible
    while (lo + 1 < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (countFree(mid) >= k) lo = mid;
        else hi = mid;
    }

    // Reconstruct k distinct valid positions for the optimal d = lo.
    vector<long long> res;
    long long cur = 0;
    for (int i = 0; i < n && (int)res.size() < k; i++) {
        long long loF = max(0LL, a[i] - lo + 1);
        long long hiF = min(x, a[i] + lo - 1);
        while (cur < loF && (int)res.size() < k) res.push_back(cur++);
        if (hiF + 1 > cur) cur = hiF + 1;
    }
    while (cur <= x && (int)res.size() < k) res.push_back(cur++);

    for (int i = 0; i < k; i++) cout << res[i] << " \n"[i + 1 == k];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
