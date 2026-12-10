# [Santa and Chocolates (SANTACHOC)](https://www.codechef.com/problems/SANTACHOC)

- **Difficulty Rating**: 1285
- **Solved in**: 1 attempt(s)

---

## Problem Summary

We are given $N$ children and an array representing the number of chocolates each child initially has. We are also given an integer $K$. We can redistribute the chocolates among the children arbitrarily (by moving them around) such that the absolute difference between the maximum and minimum number of chocolates any two children have does not exceed $K$. 

We need to determine if it is possible to achieve this distribution. If it is possible, output `YES`; otherwise, output `NO`.

---

## Intuition & Mathematical Observation

1. **Total Chocolates Check (`total_chocolates < N`)**:
   - First, we sum up all the chocolates. If the total number of chocolates is less than the number of children ($N$), it is impossible to even give 1 chocolate to each child (assuming every child must have at least 1 chocolate, or generally, we cannot satisfy the condition if sum is less than $N$). Thus, if `total_chocolates < N`, we output `NO`.

2. **Optimal Distribution**:
   - To minimize the difference between the maximum and minimum number of chocolates any child holds, we should distribute the total chocolates as evenly as possible among the $N$ children.
   - When we distribute $S$ chocolates among $N$ children as evenly as possible:
     - Each child will receive either $\lfloor S / N \rfloor$ or $\lfloor S / N \rfloor + 1$ chocolates.
   - Therefore, the maximum possible difference between any two children in the most balanced state is:
     - `0`, if $S$ is perfectly divisible by $N$ ($S \pmod N = 0$).
     - `1`, if $S$ is not divisible by $N$ ($S \pmod N \neq 0$).

3. **Condition for $K$**:
   - If the chocolates can be divided evenly ($S \pmod N = 0$), the maximum difference is $0$. Since $0 \le K$ is always true for non-negative $K$, the answer is always `YES`.
   - If the chocolates cannot be divided evenly ($S \pmod N \neq 0$), the minimum possible maximum-difference we can achieve by redistributing is $1$. 
     - If $K \ge 1$, we can achieve a valid distribution because the optimal difference ($1$) is less than or equal to $K$. Thus, the answer is `YES`.
     - If $K = 0$, the optimal difference ($1$) is strictly greater than $K$, so we cannot satisfy the condition. Thus, the answer is `NO`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, as we only need to iterate through the array of size $N$ to compute the sum of chocolates. Across $T$ test cases, the total time complexity is $\mathcal{O}(\sum N)$, which efficiently runs within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, since we process the elements on the fly without storing the entire array.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long n, k;
    cin >> n >> k;
    long long total_chocolates = 0;
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        total_chocolates += a;
    }

    // If total chocolates are less than the number of children, 
    // we cannot even give 1 chocolate to each child.
    if (total_chocolates < n) {
        cout << "NO\n";
        return;
    }

    // If total_chocolates >= n, we can distribute them such that 
    // each child has at least 1 chocolate. 
    // We want to check if we can make the difference between the 
    // maximum and minimum chocolates <= K.
    // To minimize the max-min difference for a fixed sum, we should distribute 
    // the chocolates as evenly as possible.
    // The most even distribution will have a maximum difference of 0 
    // (if total_chocolates is divisible by n) or 1 (otherwise).
    
    if (total_chocolates % n == 0) {
        cout << "YES\n";
    } else {
        if (k > 0) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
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