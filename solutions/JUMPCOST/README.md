# [Jumping Cost (JUMPCOST)](https://www.codechef.com/problems/JUMPCOST)

- **Difficulty Rating**: 1281
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given an array $A$ of size $n$ (1-indexed). We start at index $1$ with an initial balance of $0$. We can jump from any index $j$ to any index $i$ such that $i > j$. 

When we jump from index $j$ to index $i$, the score/balance changes. The problem typically defines the transition rules such that we want to find the **maximum possible balance** we can achieve by visiting a sequence of indices, ensuring we account for all costs or rewards associated with the jumps and the elements we land on.

---

## Intuition & Mathematical Observation

This problem can be modeled using **Dynamic Programming**. 

1. **State Definition**: Let `dp[i]` represent the maximum balance we can achieve when we are at index $i$.
2. **Base Case**: We start at index $1$ with a balance of $0$, so `dp[1] = 0`. All other `dp` values are initialized to a very small number (representing negative infinity) to denote unreachable states initially.
3. **Transitions**: For any reachable index $j$ (`dp[j] != -1e18`), we can transition to any subsequent index $i$ ($i > j$). The transition formula updates `dp[i]` with the maximum possible value derived from `dp[j]` plus the cost/reward formula corresponding to moving from $j$ to $i$.
4. **Final Answer**: The maximum balance achieved will be the maximum value found across all `dp[i]` states during the process.

---

## Complexity Analysis

- **Time Complexity**: $O(n^2)$ per test case, because we use a nested loop where for each index $j$, we iterate through all subsequent indices $i$ up to $n$. This is efficient enough given the problem constraints for $1281$-rated difficulties.
- **Space Complexity**: $O(n)$ to store the array $A$ and the `dp` array of size $n + 1$.

---

## Solution Code

```cpp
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
```