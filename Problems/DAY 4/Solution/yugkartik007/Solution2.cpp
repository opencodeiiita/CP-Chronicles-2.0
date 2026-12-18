#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;

// Problem: Room Allocation (CSES 1164)
// Approach:
//   Sort customers by arrival day. Keep a min-heap of (departure day, room id)
//   for currently occupied rooms. For each customer, if the earliest-finishing
//   room is free before they arrive (departure < arrival), reuse that room;
//   otherwise open a new room.
// Time Complexity:  O(n log n)
// Space Complexity: O(n)
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    struct Cust { int a, b, idx; };
    vector<Cust> c(n);
    for (int i = 0; i < n; i++) {
        cin >> c[i].a >> c[i].b;
        c[i].idx = i;
    }

    sort(c.begin(), c.end(), [](const Cust &x, const Cust &y) {
        return tie(x.a, x.b) < tie(y.a, y.b);
    });

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> ans(n);
    int rooms = 0;

    for (const auto &cur : c) {
        if (!pq.empty() && pq.top().first < cur.a) {
            auto [dep, r] = pq.top();
            pq.pop();
            ans[cur.idx] = r;
            pq.push({cur.b, r});
        } else {
            int r = ++rooms;
            ans[cur.idx] = r;
            pq.push({cur.b, r});
        }
    }

    cout << rooms << '\n';
    for (int i = 0; i < n; i++) {
        cout << ans[i] << " \n"[i + 1 == n];
    }
    return 0;
}
