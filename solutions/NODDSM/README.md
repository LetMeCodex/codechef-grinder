# [No Odd Sum (NODDSM)](https://www.codechef.com/problems/NODDSM)

- **Difficulty Rating**: 1041
- **Solved in**: 2 attempt(s)

---

## Problem Summary

We are given an array consisting only of $1$s and $2$s. We want to make all elements in the array equal using the minimum number of operations. In one operation, we can either:
1. Choose two elements equal to $1$ and change them both to $2$.
2. Choose two elements equal to $2$ and change them both to $1$.

We need to find the minimum operations required so that either all elements become $1$s or all elements become $2$s.

---

## Intuition & Mathematical Observation

Let the total count of $1$s be `count1` and the total count of $2$s be `count2`.

1. **Already Good Array**: If either `count1 == 0` or `count2 == 0`, all elements are already the same. The answer is `0`.

2. **Parity Constraint for Changing all elements to $2$**:
   - To make all elements $2$, we need to eliminate all $1$s (i.e., make `count1 = 0`).
   - Each operation that reduces the number of $1$s takes two $1$s and turns them into $2$s. This decreases `count1` by $2$.
   - Because we always change `count1` by an **even amount** ($-2$ or $+2$), the parity of `count1` remains invariant. 
   - If `count1` is **odd**, it is impossible to reach $0$ (since $0$ is even). Therefore, we **cannot** make all elements $2$. Our only option is to make all elements $1$ by converting all $2$s to $1$s, which takes `count2` operations.

3. **Even Count of $1$s**:
   - If `count1` is **even**, we have two valid strategies:
     - **Strategy A:** Convert all $1$s to $2$s. The cost is `count1 / 2` operations.
     - **Strategy B:** Convert all $2$s to $1$s. The cost is `count2` operations.
     - We take the minimum of these two costs: `min(count1 / 2, count2)`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, where $N$ is the size of the array. We iterate through the array once to count the occurrences of $1$s and $2$s.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, as we only use a few variables to store counts.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    int count1 = 0, count2 = 0;
    for (int i = 0; i < n; ++i) {
        int a;
        cin >> a;
        if (a == 1) count1++;
        else count2++;
    }

    // If already good (either all 1s or all 2s)
    if (count1 == 0 || count2 == 0) {
        cout << 0 << "\n";
        return;
    }

    // If count1 is odd, the parity of count1 is odd. 
    // Since both operations change count1 by an even amount (+2 or -2),
    // we can never reach count1 = 0 (which is even). 
    // Thus, we cannot make all numbers 2s. We must make all numbers 1s.
    if (count1 % 2 != 0) {
        cout << count2 << "\n";
    } else {
        // If count1 is even, we can either make all numbers 2s (cost: count1 / 2)
        // or make all numbers 1s (cost: count2).
        cout << min(count1 / 2, count2) << "\n";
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