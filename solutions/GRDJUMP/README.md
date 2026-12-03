# [Grid Jump (GRDJUMP)](https://www.codechef.com/problems/GRDJUMP)

- **Difficulty Rating**: 1148
- **Solved in**: 1 attempt(s)

## Problem Summary
We are tasked with finding the minimum cost to reach a destination cell $(A, B)$ on a 2D grid starting from the origin $(0, 0)$. 
We can make moves of certain types, each with its associated cost:
1. Moving 1 or 2 steps horizontally (right) with cost $P$.
2. Moving 1 or 2 steps vertically (up) with cost $Q$.
3. Moving diagonally (1 step right and 1 step up simultaneously) with cost $R$.

We need to compute the minimum total cost required to arrive at $(A, B)$.

---

## Intuition & Mathematical Observation
Since the maximum coordinate values for $A$ and $B$ are small (typically up to 100 in such grid DP problems), we can apply **Dynamic Programming**. 

Let `dp[x][y]` be the minimum cost required to reach the cell `(x, y)` from `(0, 0)`.
- The base case is the starting point: `dp[0][0] = 0`.
- For any other cell `(x, y)`, we can reach it from five possible previous states:
  - `(x - 1, y)` by moving right with cost $P$
  - `(x - 2, y)` by moving right with cost $P$
  - `(x, y - 1)` by moving up with cost $Q$
  - `(x, y - 2)` by moving up with cost $Q$
  - `(x - 1, y - 1)` by moving diagonally with cost $R$

By iterating through all coordinates from `0` to $A$ and `0` to $B$ in row-major order, we can safely compute the optimal cost for each cell using already computed sub-problems.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(A \times B)$ per test case, as we iterate through a grid of size $(A + 1) \times (B + 1)$ and perform a constant number of operations for each cell.
- **Space Complexity**: $\mathcal{O}(A \times B)$ to store the 2D DP table.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long A, B, P, Q, R;
    cin >> A >> B >> P >> Q >> R;
    
    // DP state: min cost to reach (x, y)
    // Since coordinates are up to 100, we can use a 2D vector or just compute min cost.
    vector<vector<long long>> dp(A + 1, vector<long long>(B + 1, -1));
    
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
```