# [Pair Pain (PAIRPAIN)](https://www.codechef.com/problems/PAIRPAIN)

- **Difficulty Rating**: 1327
- **Solved in**: 1 attempt(s)

---

## Problem Summary
Given an array $A$ of $N$ positive integers, we need to find the number of pairs of indices $(i, j)$ such that $1 \le i < j \le N$ and the following inequality holds:
$$A_i + A_j \ge A_i \times A_j$$

---

## Intuition & Mathematical Observation

Instead of checking all $\frac{N(N-1)}{2}$ pairs (which would take $O(N^2)$ time and lead to a Time Limit Exceeded), we can analyze the inequality algebraically for different values of $A_i$ and $A_j$:

1. **When one of the elements is $1$ (say $A_i = 1$):**
   - The inequality becomes $1 + A_j \ge 1 \times A_j$, which simplifies to $1 + A_j \ge A_j$.
   - This inequality is **always true** for any positive integer $A_j$.
   - Therefore, **any `1` paired with any other element** in the array forms a valid pair.
   - Also, any pair formed by **two `1`s** is valid ($1 + 1 \ge 1 \times 1 \implies 2 \ge 1$).

2. **When both elements are greater than $1$ (i.e., $A_i \ge 2$ and $A_j \ge 2$):**
   - Let's test small values:
     - If both are `2`: $2 + 2 = 4$ and $2 \times 2 = 4$ ($4 \ge 4$, **Valid**).
     - If one is `2` and the other is `3`: $2 + 3 = 5$ and $2 \times 3 = 6$ ($5 < 6$, **Invalid**).
     - If both are $\ge 3$ (e.g., $3$ and $3$): $3 + 3 = 6$ and $3 \times 3 = 9$ ($6 < 9$, **Invalid**).
   - As elements grow larger, the product grows much faster than the sum. Thus, among elements strictly greater than $1$, the **only valid pairs are between two `2`s**.

### Counting Strategy:
- Count the frequency of `1`s (let's call it `count1`).
- Count the frequency of `2`s (let's call it `count2`).
- **Total valid pairs** = 
  1. Pairs where at least one element is `1`: 
     - `1` paired with elements other than `1`: `count1 * (n - count1)`
     - `1` paired with another `1`: `count1 * (count1 - 1) / 2`
  2. Pairs where both elements are `2`: 
     - `count2 * (count2 - 1) / 2`

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, as we only need a single pass through the array to count the frequencies of `1` and `2`.
- **Space Complexity**: $\mathcal{O}(N)$ to store the array elements (which can also be optimized to $\mathcal{O}(1)$ by processing inputs on the fly).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    long long count1 = 0;
    long long count2 = 0;
    
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] == 1) {
            count1++;
        } else if (a[i] == 2) {
            count2++;
        }
    }
    
    // Condition: A_i + A_j >= A_i * A_j
    // Let's analyze for positive integers:
    // If either A_i = 1 or A_j = 1:
    // 1 + X >= 1 * X  =>  1 + X >= X  which is ALWAYS TRUE for any positive X.
    // So any '1' paired with ANY other element in the array forms a valid pair.
    // Number of such pairs = count1 * (n - count1).
    // Also, all pairs among the '1's themselves are valid: count1 * (count1 - 1) / 2.
    // Total pairs involving at least one '1' = count1 * n - count1 * (count1 + 1) / 2.
    
    long long ans = 0;
    
    // Pairs where at least one element is 1
    ans += count1 * (n - count1);
    ans += count1 * (count1 - 1) / 2;
    
    // Now consider elements > 1.
    // If both A_i >= 2 and A_j >= 2:
    // A_i + A_j >= A_i * A_j
    // If both are 2: 2 + 2 = 4, 2 * 2 = 4 (Valid: 4 >= 4)
    // If one is 2 and the other is > 2 (say 3): 2 + 3 = 5, 2 * 3 = 6 (Invalid: 5 < 6)
    // If both are >= 3 (say 3 and 3): 3 + 3 = 6, 3 * 3 = 9 (Invalid: 6 < 9)
    // So among elements > 1, the ONLY valid pairs are between two 2s.
    // Number of pairs of 2s = count2 * (count2 - 1) / 2.
    
    ans += count2 * (count2 - 1) / 2;
    
    cout << ans << "\n";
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