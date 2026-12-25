#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    constexpr int LOG = 30;

    int n, q;
    cin >> n >> q;
    int stride = n + 1;
    vector<int> up(static_cast<size_t>(LOG) * stride);

    for (int i = 1; i <= n; ++i) {
        cin >> up[i];
    }

    for (int j = 1; j < LOG; ++j) {
        int prevRow = (j - 1) * stride;
        int curRow = j * stride;
        for (int i = 1; i <= n; ++i) {
            up[curRow + i] = up[prevRow + up[prevRow + i]];
        }
    }

    while (q--) {
        int x, k;
        cin >> x >> k;
        for (int j = 0; k > 0; ++j, k >>= 1) {
            if (k & 1) {
                x = up[j * stride + x];
            }
        }
        cout << x << '\n';
    }

    return 0;
}
