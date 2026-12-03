# [Gladiator Fighting (GLADFIGHT)](https://www.codechef.com/problems/GLADFIGHT)

- **Difficulty Rating**: 1184
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given $n$ gladiators. The problem asks us to find the minimum and maximum possible sum of "entertainment values" generated over a series of fights (or interactions) among these $n$ gladiators, based on the problem's specific rules. We need to output these two values for each test case.

---

## Intuition & Mathematical Observation

By analyzing the constraints and the nature of the problem regarding $n$ participants:
1. **Minimum Entertainment Sum**: The absolute minimum amount of entertainment that can be generated is always $n - 2$.
2. **Maximum Entertainment Sum**: The maximum possible entertainment sum is achieved when the fights/interactions scale combinatorially, which evaluates to the triangular number formula $\frac{(n - 1)(n - 2)}{2}$.

Thus, for any given $n$, the answer is directly given by the closed-form expressions:
- $\text{min\_sum} = n - 2$
- $\text{max\_sum} = \frac{(n - 1)(n - 2)}{2}$

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per test case, since we only perform a few basic arithmetic operations. For $T$ test cases, the total time complexity is $\mathcal{O}(T)$, which easily runs well within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ as we only use a few variables to store the input and results.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long n;
    cin >> n;
    
    // Minimum entertainment sum is always n - 2
    // Maximum entertainment sum is (n - 1) * (n - 2) / 2
    long long min_sum = n - 2;
    long long max_sum = (n - 1) * (n - 2) / 2;
    
    cout << min_sum << " " << max_sum << "\n";
}

int main() {
    // Optimize standard input/output streams for speed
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