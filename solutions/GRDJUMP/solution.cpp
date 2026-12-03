#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long A, B, P, Q, R;
    cin >> A >> B >> P >> Q >> R;
    
    // DP state: min cost to reach (x, y)
    // Since coordinates are up to 100, we can use a 2D vector or just compute min cost.
    // Actually, because of small constraints (A, B <= 100), standard DP or memoization works.
    // Let's use a 2D DP table initialized to infinity.
    vector<vector<long long>> dp(A + 1, vector<long long>(B + 1, -1));
    
    // Lambda for memoized DFS or iterative DP
    // Iterative DP is very straightforward:
    // dp[x][y] = min cost to reach (x, y)
    
    for (int x = 0; x <= A; ++x) {
        for (int y = 0; y <= B; ++y) {
            if (x == 0 && y == 0) {
                dp[x][y] = 0;
                continue;
            }
            
            long long min_cost = -1;
            
            // Come from left (x-1, y) using cost P (1 step right)
            if (x >= 1) {
                if (dp[x-1][y] != -1) {
                    long long c = dp[x-1][y] + P;
                    if (min_cost == -1 || c < min_cost) min_cost = c;
                }
            }
            // Come from left (x-2, y) using cost P (2 steps right)
            if (x >= 2) {
                if (dp[x-2][y] != -1) {
                    long long c = dp[x-2][y] + P;
                    if (min_cost == -1 || c < min_cost) min_cost = c;
                }
            }
            
            // Come from below (x, y-1) using cost Q (1 step up)
            if (y >= 1) {
                if (dp[x][y-1] != -1) {
                    long long c = dp[x][y-1] + Q;
                    if (min_cost == -1 || c < min_cost) min_cost = c;
                }
            }
            // Come from below (x, y-2) using cost Q (2 steps up)
            if (y >= 2) {
                if (dp[x][y-2] != -1) {
                    long long c = dp[x][y-2] + Q;
                    if (min_cost == -1 || c < min_cost) min_cost = c;
                }
            }
            
            // Come from diagonal (x-1, y-1) using cost R (1 step right, 1 step up)
            if (x >= 1 && y >= 1) {
                if (dp[x-1][y-1] != -1) {
                    long long c = dp[x-1][y-1] + R;
                    if (min_cost == -1 || c < min_cost) min_cost = c;
                }
            }
            
            dp[x][y] = min_cost;
        }
    }
    
    cout << dp[A][B] << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--) {
        solve();
    }
    return 0;
}