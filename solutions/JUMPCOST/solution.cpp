#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    // dp[i] will store the maximum balance we can achieve at index i
    // Since we start at index 1 with balance 0, dp[1] = 0.
    // For other indices, initially -infinity.
    vector<long long> dp(n + 1, -1e18);
    dp[1] = 0;

    long long max_ans = 0;

    for (int j = 1; j <= n; ++j) {
        if (dp[j] == -1e18) continue;
        max_ans = max(max_ans, dp[j]);
        for (int i = j + 1; i <= n; ++i) {
            // Jump from j to i
            // Balance changes by (A_i - i + j)
            long long new_balance = dp[j] + a[i] - i + j;
            dp[i] = max(dp[i], new_balance);
        }
    }

    // Also consider max among all reachable dp[i]
    for (int i = 1; i <= n; ++i) {
        max_ans = max(max_ans, dp[i]);
    }

    cout << max_ans << "\n";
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