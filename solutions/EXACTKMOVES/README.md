# [Exactly K Moves (EXACTKMOVES)](https://www.codechef.com/problems/EXACTKMOVES)

- **Difficulty Rating**: 620
- **Solved in**: 1 attempt(s)

## Problem Summary
Chef wants to reach step $N$ starting from step $0$. In each move, Chef can choose to climb either **1 step** or **2 steps**. We need to determine if it is possible for Chef to reach exactly step $N$ in **exactly $K$ moves**.

## Intuition & Mathematical Observation
To solve this problem, we need to analyze the minimum and maximum possible total height Chef can cover in $K$ moves:
1. **Minimum Height:** If Chef takes all $1$-step moves, the total distance covered in $K$ moves is $K \times 1 = K$. Therefore, $N$ must be at least $K$ ($N \ge K$).
2. **Maximum Height:** If Chef takes all $2$-step moves, the total distance covered in $K$ moves is $K \times 2 = 2K$. Therefore, $N$ cannot exceed $2K$ ($N \le 2K$).

Any total height between $K$ and $2K$ (inclusive) is achievable because we can flexibly mix $1$-step and $2$-step moves to hit any intermediate integer value. Thus, the condition for reaching step $N$ in exactly $K$ moves is:
$$K \le N \le 2K$$

If this condition holds, the answer is `YES`; otherwise, it is `NO`.

## Complexity Analysis
- **Time Complexity**: $\mathcal{O}(1)$ per test case. With $T$ test cases, the total time complexity is $\mathcal{O}(T)$, which easily runs within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, as we only use a few integer variables.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;
    
    // In each move, Chef can climb 1 or 2 steps.
    // To reach step N in exactly K moves:
    // The minimum height he can reach in K moves is K (all moves of 1 step).
    // The maximum height he can reach in K moves is 2 * K (all moves of 2 steps).
    // Thus, we need K <= N <= 2 * K.
    
    if (n >= k && n <= 2 * k) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }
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