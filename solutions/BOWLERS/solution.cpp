#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, k, l;
    cin >> n >> k >> l;

    // Condition 1: Total overs N cannot exceed K * L
    // Condition 2: If N > 1, we cannot have K = 1 because a bowler cannot bowl two consecutive overs.
    if (n > k * l || (n > 1 && k == 1)) {
        cout << -1 << "\n";
        return;
    }

    // We can distribute the bowlers in a round-robin fashion: 1, 2, ..., K, 1, 2, ..., K, ...
    // Since N <= K * L, each bowler will be used at most L times.
    // Also, since K >= 2 (if N > 1), a bowler will never bowl two consecutive overs.
    for (int i = 0; i < n; ++i) {
        cout << (i % k) + 1 << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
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