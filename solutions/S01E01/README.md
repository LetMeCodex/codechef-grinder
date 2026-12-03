# [The One Where It All Began (S01E01)](https://www.codechef.com/problems/S01E01)

- **Difficulty Rating**: 1106
- **Solved in**: 1 attempt(s)

## Problem Summary
We are given $N$ cookies and need to determine whether it is possible to distribute all of them among 6 friends such that:
1. Each friend receives **at least one** cookie (positive integers).
2. No two friends receive the **same number** of cookies (distinct amounts).

If such a distribution is possible, output `YES`; otherwise, output `NO`.

---

## Intuition & Mathematical Observation
To make it possible to give 6 friends distinct positive amounts of cookies, we need to minimize the total number of cookies required. 

The smallest possible distinct positive integers for 6 friends are:
$$1, 2, 3, 4, 5, 6$$

Let's find the sum of these minimum quantities:
$$\text{Minimum sum} = 1 + 2 + 3 + 4 + 5 + 6 = 21$$

- If $N < 21$, it is mathematically impossible to give 6 friends 6 distinct positive amounts of cookies because the sum would be strictly less than the minimum required sum of 21.
- If $N \ge 21$, we can always allocate the first 6 amounts as $1, 2, 3, 4, 5, 6$ and add any remaining excess cookies to one of the friends (ensuring the amounts remain distinct). 

Thus, the condition for a valid distribution reduces to checking whether $N \ge 21$.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per testcase, as we only perform a single comparison. For $T$ test cases, the total time complexity is $\mathcal{O}(T)$.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, since we only use a few scalar variables.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    // We need to divide N cookies among 6 friends such that:
    // 1. Each friend gets at least one cookie.
    // 2. No two friends get the same number of cookies.
    // To minimize the total number of cookies needed for 6 friends with distinct positive amounts,
    // the smallest possible distinct quantities are 1, 2, 3, 4, 5, 6.
    // The sum of these minimum quantities is 1 + 2 + 3 + 4 + 5 + 6 = 21.
    // Therefore, N must be at least 21.
    
    if (n >= 21) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }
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