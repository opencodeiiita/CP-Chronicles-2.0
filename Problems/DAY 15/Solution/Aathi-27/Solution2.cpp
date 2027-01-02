// Problem: CSES 1732 - Finding Borders
// Print the lengths of all borders of the string, in increasing order.
// A border is a proper prefix that is also a suffix.
//
// Approach
// Compute the prefix function pi, where pi[i] is the length of the longest proper
// border of the prefix ending at i. The longest border of the whole string is
// pi[n-1]; every other border is the longest border of that prefix, so following
// pi from n-1 down to 0 enumerates all border lengths. They come out largest
// first, so they are collected and printed in reverse.
//
// Time complexity:  O(n)
// Space complexity: O(n) for the prefix function array.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();

    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }

    vector<int> borders;
    int k = pi[n - 1];
    while (k > 0) {
        borders.push_back(k);
        k = pi[k - 1];
    }

    for (int i = (int)borders.size() - 1; i >= 0; i--) {
        cout << borders[i];
        if (i > 0) cout << ' ';
    }
    cout << '\n';
    return 0;
}
