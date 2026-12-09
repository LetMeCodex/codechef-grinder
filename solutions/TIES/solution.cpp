#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
    }

    if (sum % n != 0) {
        cout << "No\n";
        return;
    }

    long long target = sum / n;

    // The operation allows us to take 2^k (where k >= 1, so 2^k is even: 2, 4, 8, ...)
    // from one pile and add to another.
    // This means the difference (A_i - target) for each element must be even.
    // Why? Because taking/giving 2^k (which is always even) changes the parity of the number of candies.
    // Wait, adding/subtracting an even number preserves the parity of (A_i - target).
    // Specifically, if we start with A_i, we add or subtract even numbers ($2^k$).
    // Thus A_i mod 2 must be congruent to target mod 2, which means (A_i - target) must be even.
    // Is that sufficient? Yes, because we can break down any even difference into a sum of powers of 2 (binary representation),
    // and since we can transfer candies between any pairs, we can fix all differences if they are all even.

    for (int i = 0; i < n; i++) {
        if (abs(a[i] - target) % 2 != 0) {
            cout << "No\n";
            return;
        }
    }

    cout << "Yes\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}