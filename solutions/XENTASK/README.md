# [Xenny and Alternating Tasks (XENTASK)](https://www.codechef.com/problems/XENTASK)

- **Difficulty Rating**: 1110
- **Solved in**: 1 attempt(s)

## Problem Summary
There are $N$ tasks to be completed. Two people, Xenny and Yana, share the workload. For each task $i$ (from $0$ to $N-1$), we are given the time it takes Xenny to complete it ($X_i$) and the time it takes Yana to complete it ($Y_i$). 

The tasks must be completed in order, and they must alternate between Xenny and Yana (i.e., if person A does task $i$, person B must do task $i+1$). We need to find the minimum total time required to complete all $N$ tasks under the given constraints.

---

## Intuition & Mathematical Observation

Since the tasks must alternate between the two workers, there are only two possible assignment patterns for the tasks (using 0-based indexing):

1. **Pattern 1**: Xenny handles all even-indexed tasks ($0, 2, 4, \dots$) and Yana handles all odd-indexed tasks ($1, 3, 5, \dots$).
2. **Pattern 2**: Yana handles all even-indexed tasks ($0, 2, 4, \dots$) and Xenny handles all odd-indexed tasks ($1, 3, 5, \dots$).

We can calculate the total time taken for both patterns:
- For `time1` (Pattern 1): Add $X_i$ when $i$ is even and $Y_i$ when $i$ is odd.
- For `time2` (Pattern 2): Add $Y_i$ when $i$ is even and $X_i$ when $i$ is odd.

The answer will simply be the minimum of these two calculated totals: $\min(\text{time1}, \text{time2})$.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, as we iterate through the arrays of size $N$ once to compute the totals.
- **Space Complexity**: $\mathcal{O}(N)$ per test case to store the time arrays $X$ and $Y$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) {
        cin >> x[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> y[i];
    }

    long long time1 = 0; // Option 1: Xenny does even indices (0, 2, 4...), Yana does odd indices (1, 3, 5...)
    long long time2 = 0; // Option 2: Yana does even indices (0, 2, 4...), Xenny does odd indices (1, 3, 5...)

    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) {
            time1 += x[i];
            time2 += y[i];
        } else {
            time1 += y[i];
            time2 += x[i];
        }
    }

    cout << min(time1, time2) << "\n";
}

int main() {
    // Fast I/O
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