#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Problem: Even Positions (Codeforces 1997C)
// Approach:
//   Walk left to right keeping a stack of unmatched '(' indices.
//   - At '_', if there is an unmatched '(', close it with ')' right away
//     so the bracket pair distance is as small as possible; otherwise put '('.
//   - At '(' or ')', push or pop normally and add (current index - open index)
//     to the total cost.
// Time Complexity:  O(n) per test case
// Space Complexity: O(n)
void solve() {
    int n;
    string s;
    cin >> n >> s;

    vector<int> st;
    long long cost = 0;
    for (int i = 0; i < n; i++) {
        if (s[i] == '_') {
            if (!st.empty()) {
                cost += i - st.back();
                st.pop_back();
            } else {
                st.push_back(i);
            }
        } else if (s[i] == '(') {
            st.push_back(i);
        } else {
            cost += i - st.back();
            st.pop_back();
        }
    }
    cout << cost << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
