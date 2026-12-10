# [Weird Walk (WWALK)](https://www.codechef.com/problems/WWALK)

- **Difficulty Rating**: 1274
- **Solved in**: 2 attempt(s)

---

## Problem Summary

Alice and Bob both walk along a straight path for $n$ steps. For each step $i$ (from $1$ to $n$):
- Alice walks a distance of $A_i$ units.
- Bob walks a distance of $B_i$ units.

A walk is defined as "weird" during the $i$-th step if:
1. Alice and Bob are at the **exact same position** at the **start** of the $i$-th step.
2. They walk at the **same speed** during the $i$-th step (i.e., $A_i = B_i$).

We need to calculate the total distance they walk together during all the weird steps combined.

---

## Intuition & Mathematical Observation

Instead of simulating or tracking positions sub-step by sub-step, we can process the walk step-by-step from $i = 0$ to $n-1$:
1. We maintain the current positions of Alice (`pos_a`) and Bob (`pos_b`), both starting at `0`.
2. At the beginning of the $i$-th step, we check two conditions simultaneously:
   - Are they at the same position? (`pos_a == pos_b`)
   - Are they moving the same distance in this step? (`A[i] == B[i]`)
3. If both conditions hold true, then this entire $i$-th step is a "weird walk", and we add $A_i$ (or $B_i$) to our `weird_dist` counter.
4. Finally, we update their positions by adding $A_i$ and $B_i$ respectively, and move on to the next step.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, since we iterate through the arrays $A$ and $B$ of size $N$ exactly once. Across $T$ test cases, the total time complexity is $\mathcal{O}(\sum N)$, which easily passes within the time limit.
- **Space Complexity**: $\mathcal{O}(N)$ per test case to store the arrays $A$ and $B$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    long long pos_a = 0, pos_b = 0;
    long long weird_dist = 0;

    for (int i = 0; i < n; i++) {
        // Check if they are at the same position at the start of the step
        // and if they walk the same distance during this step.
        if (a[i] == b[i] && pos_a == pos_b) {
            weird_dist += a[i];
        }
        // Update positions for the next step
        pos_a += a[i];
        pos_b += b[i];
    }

    cout << weird_dist << "\n";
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