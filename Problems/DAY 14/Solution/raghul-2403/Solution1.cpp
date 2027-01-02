#include <iostream>
using namespace std;
constexpr long long MOD = 1000000007;

long long power(long long x, int e) {
    long long result = 1;
    while (e) {
        if (e & 1) result = result * x % MOD;
        x = x * x % MOD;
        e >>= 1;
    }
    return result;
}

// Odd lengths are impossible. For 2k brackets, reflection gives the
// Catalan number (2k)! / (k! * (k+1)!). Invert the denominator once.
// Time O(n + log MOD), space O(1).
int main() {
    int n;
    cin >> n;
    if (n % 2) {
        cout << 0 << '\n';
        return 0;
    }
    long long fact = 1, half = 1;
    for (int i = 1; i <= n; ++i) {
        fact = fact * i % MOD;
        if (i == n / 2) half = fact;
    }
    long long denominator = half * half % MOD * (n / 2 + 1) % MOD;
    cout << fact * power(denominator, MOD - 2) % MOD << '\n';
}
