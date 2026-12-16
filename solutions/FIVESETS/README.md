# [Five Setters (FIVESETS)](https://www.codechef.com/problems/FIVESETS)

- **Difficulty Rating**: -1
- **Solved in**: 2 attempt(s)

---

## Problem Summary
We are given two integers:
- $N$: The total number of matches played.
- $S$: The total number of sets played across all $N$ matches.

Each match can either be a 3-set, 4-set, or 5-set match. We want to **minimize** the number of 5-set matches. We need to find this minimum number of 5-set matches such that it is possible to distribute the remaining sets among the other matches (each taking either 3 or 4 sets).

---

## Intuition & Mathematical Observation

Let $x$ be the number of 5-set matches. Since we want to minimize $x$, we can simply iterate through all possible values of $x$ from $0$ up to $N$ in increasing order. The first $x$ that satisfies the validity conditions will be our answer.

For a fixed $x$:
1. The number of remaining matches is $\text{rem\_matches} = N - x$.
2. The number of remaining sets to be distributed among these remaining matches is $\text{rem\_sets} = S - 5x$.

The remaining matches can only be 3-set or 4-set matches. Therefore, the minimum possible number of sets these remaining matches can consume is $3 \times \text{rem\_matches}$ (if all of them are 3-set matches), and the maximum possible number of sets is $4 \times \text{rem\_matches}$ (if all of them are 4-set matches).

Thus, a configuration is valid if and only if:
$$\text{3} \times \text{rem\_matches} \le \text{rem\_sets} \le \text{4} \times \text{rem\_matches}$$

As soon as we find the smallest $x$ satisfying this inequality, we print $x$ and terminate.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$. In the worst case, we iterate through all possible values of $x$ from $0$ to $N$. Given typical constraints, this linear scan is extremely fast and well within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$. Only a few variables (`long long`) are used, requiring constant extra space.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long N, S;
    if (!(cin >> N >> S)) return;

    // We want to minimize the number of 5-set matches, let's call it x.
    // Iterate over x from 0 to N.
    for (long long x = 0; x <= N; ++x) {
        long long rem_matches = N - x;
        long long rem_sets = S - 5 * x;
        
        // The remaining matches (rem_matches) can only be 3-set or 4-set matches.
        // Thus, the total sets for these matches must be between 3 * rem_matches and 4 * rem_matches.
        if (rem_sets >= 3 * rem_matches && rem_sets <= 4 * rem_matches) {
            cout << x << "\n";
            return;
        }
    }
}

int main() {
    // Optimize standard I/O operations for performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    // Single test case as per the problem description
    solve();
    
    return 0;
}
```