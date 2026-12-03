# [Bowling Strategy (BOWLERS)](https://www.codechef.com/problems/BOWLERS)

- **Difficulty Rating**: 1366
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We need to assign bowlers to $N$ consecutive overs such that:
1. There are $K$ available bowlers, numbered $1$ to $K$.
2. Each bowler can bowl at most $L$ overs in total.
3. No bowler can bowl two consecutive overs (i.e., if bowler $X$ bowls over $i$, they cannot bowl over $i+1$).

If a valid assignment of bowlers for the $N$ overs exists, we need to output the sequence of bowler IDs. If it is impossible, output `-1`.

---

## Intuition & Mathematical Observation

To determine if a valid bowling strategy is possible, we must consider two main constraints:

1. **Maximum Capacity Constraint:** 
   We have $K$ bowlers, and each can bowl at most $L$ times. Therefore, the maximum total number of overs that can be bowled is $K \times L$. If the required number of overs $N$ exceeds $K \times L$, it is impossible to satisfy the constraints, and we must output `-1`.

2. **Consecutive Overs Constraint ($K=1$):** 
   If there is only $1$ bowler ($K = 1$), they would have to bowl consecutive overs if $N > 1$. Since no bowler is allowed to bowl two consecutive overs, any test case where $N > 1$ and $K = 1$ is impossible, yielding `-1`.

**Construction Strategy:**
If the above conditions are met, a valid schedule can always be constructed using a simple round-robin approach. We cycle through the bowlers from $1$ to $K$ repeatedly for each over:
$$\text{Bowler ID} = (i \pmod K) + 1$$
Since $N \le K \times L$, no bowler will be assigned more than $L$ overs. Furthermore, since $K \ge 2$ whenever $N > 1$, the same bowler will never be chosen in two consecutive turns.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, as we iterate $N$ times to print the bowler sequence. Across $T$ test cases, the total time complexity is $\mathcal{O}(\sum N)$, which efficiently runs well within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, since we generate and print the solution on the fly without storing the entire sequence in memory.

---

## Solution Code

```cpp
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
    // Optimize standard I/O operations for speed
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