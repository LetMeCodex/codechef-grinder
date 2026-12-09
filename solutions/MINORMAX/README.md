# [Minimum or Maximum (MINORMAX)](https://www.codechef.com/problems/MINORMAX)

- **Difficulty Rating**: 1233
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given an array $B$ of size $N$. We need to determine if there exists an array $A$ of size $N$ such that for every index $i$ ($1 \le i \le N$), the element $B[i]$ is equal to either the **minimum** or the **maximum** of the prefix $A[1 \dots i]$. That is:
$$B[i] = \min(A_1, A_2, \dots, A_i) \quad \text{or} \quad B[i] = \max(A_1, A_2, \dots, A_i)$$

If such an array $A$ can be formed, we output `YES`; otherwise, output `NO`.

---

## Intuition & Mathematical Observation

Let $\text{MIN}_i$ and $\text{MAX}_i$ denote the running minimum and running maximum of the prefix $A[1 \dots i]$, respectively. 

For each step $i$ (starting from $i = 1$ with $\text{MIN}_1 = \text{MAX}_1 = B[1]$):
- The problem states that $B[i]$ must be equal to $\text{MIN}_i$ or $\text{MAX}_i$.
- If we choose to set $A_i = B[i]$, then:
  - If $B[i]$ acts as the new maximum, it must satisfy $B[i] \ge \text{MAX}_{i-1}$.
  - If $B[i]$ acts as the new minimum, it must satisfy $B[i] \le \text{MIN}_{i-1}$.

Therefore, $B[i]$ is a valid extension if and only if **$B[i] \ge \text{MAX}_{i-1}$** OR **$B[i] \le \text{MIN}_{i-1}$**. 

If this condition holds, we can greedily update our running minimum and maximum as:
- $\text{MAX}_i = \max(\text{MAX}_{i-1}, B[i])$
- $\text{MIN}_i = \min(\text{MIN}_{i-1}, B[i])$

If at any point $B[i]$ falls strictly between the current minimum and maximum ($\text{MIN}_{i-1} < B[i] < \text{MAX}_{i-1}$), it is impossible to satisfy the condition, and we can immediately conclude `NO`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, as we iterate through the array of size $N$ once and perform constant-time comparisons and updates.
- **Space Complexity**: $\mathcal{O}(N)$ to store the array $B$ (can be optimized to $\mathcal{O}(1)$ auxiliary space if elements are processed on-the-fly, but $\mathcal{O}(N)$ is well within limits).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> b(n);
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    if (n == 1) {
        cout << "YES\n";
        return;
    }

    int current_min = b[0];
    int current_max = b[0];
    bool possible = true;

    for (int i = 1; i < n; i++) {
        // B[i] is valid if it can either extend the current maximum (B[i] >= current_max)
        // or extend the current minimum (B[i] <= current_min).
        if (b[i] >= current_max || b[i] <= current_min) {
            current_max = max(current_max, b[i]);
            current_min = min(current_min, b[i]);
        } else {
            possible = false;
            break;
        }
    }

    if (possible) {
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