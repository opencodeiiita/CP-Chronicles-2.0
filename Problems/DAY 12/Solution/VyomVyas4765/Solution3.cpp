#include <iostream>
using namespace std;

int up[30][200005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    for (int i = 1; i <= n; i++) {
        cin >> up[0][i];
    }

    for (int b = 1; b < 30; b++) {
        for (int i = 1; i <= n; i++) {
            up[b][i] = up[b - 1][up[b - 1][i]];
        }
    }

    for (int query = 0; query < q; query++) {
        int x, k;
        cin >> x >> k;

        for (int b = 0; b < 30; b++) {
            if ((k >> b) & 1) {
                x = up[b][x];
            }
        }

        cout << x << "\n";
    }

    return 0;
}
