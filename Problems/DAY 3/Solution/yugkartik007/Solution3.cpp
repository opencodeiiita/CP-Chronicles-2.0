#include <bits/stdc++.h>
using namespace std;

// Problem: ABC 271 F - XOR on Grid Path (AtCoder ABC271F)
// Approach:
//   Meet in the middle over the middle anti-diagonal. Every monotone
//   (down/right) path from (1,1) to (N,N) crosses each anti-diagonal
//   i + j = c exactly once; fix the middle one, c = N + 1.
//   Forward pass: DFS from (1,1) stopping at that diagonal, recording for
//   every crossing cell (i, j) a histogram of prefix XORs (the crossing
//   cell's value included). Backward pass: DFS from each crossing cell to
//   (N,N) recording a histogram of suffix XORs (crossing cell excluded).
//   A full path has XOR 0 iff prefix XOR == suffix XOR at its unique
//   crossing cell, so the answer is the sum over crossing cells and common
//   XOR values of cntPrefix * cntSuffix.
//   Each half-path has exactly N - 1 steps, so there are at most 2^(N-1)
//   states per pass (N <= 20 -> ~5·10^5 hash-map updates per pass).
// Time Complexity:  O(2^(N-1)) DFS states, O(1) expected per hash update
// Space Complexity: O(2^(N-1)) histogram entries in total
static int N;
static int A[24][24];
using Map = unordered_map<int, long long>;
static Map fw[24]; // fw[i]:  prefix-XOR histogram at crossing cell (i, N+1-i)
static Map bw[24]; // bw[i]:  suffix-XOR histogram (crossing cell excluded)

static void dfsForward(int i, int j, int x) {
    x ^= A[i][j]; // include current cell in the prefix
    if (i + j == N + 1) {
        ++fw[i][x];
        return;
    }
    if (i + 1 <= N) dfsForward(i + 1, j, x);
    if (j + 1 <= N) dfsForward(i, j + 1, x);
}

static void dfsBackward(int i, int j, int x, Map &out) {
    if (i == N && j == N) {
        ++out[x]; // x = XOR of all cells strictly after the crossing cell
        return;
    }
    if (i + 1 <= N) dfsBackward(i + 1, j, x ^ A[i + 1][j], out);
    if (j + 1 <= N) dfsBackward(i, j + 1, x ^ A[i][j + 1], out);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++)
            cin >> A[i][j];

    dfsForward(1, 1, 0);

    long long ans = 0;
    for (int i = 1; i <= N; i++) {
        int j = N + 1 - i; // crossing cell (i, j), i + j = N + 1
        dfsBackward(i, j, 0, bw[i]);
        for (auto &p : fw[i]) {
            auto it = bw[i].find(p.first);
            if (it != bw[i].end()) ans += p.second * it->second;
        }
    }

    cout << ans << '\n';
    return 0;
}
