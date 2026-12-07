# [Pyramid of Bricks (BSEX02)](https://www.codechef.com/problems/BSEX02)

- **Difficulty Rating**: 1250
- **Solved in**: 3 attempt(s)

---

## Problem Summary
We are given a certain number of bricks, $N$, and we want to build a staircase-like pyramid (or triangle) of bricks. The 1st row has 1 brick, the 2nd row has 2 bricks, the 3rd row has 3 bricks, and so on. In general, the $k$-th row contains $k$ bricks. 

We need to find the **maximum number of complete rows** we can build using at most $N$ bricks.

---

## Intuition & Mathematical Observation
If we build $k$ complete rows, the total number of bricks used will be the sum of the first $k$ natural numbers:
$$\text{Total Bricks} = 1 + 2 + 3 + \dots + k = \frac{k(k + 1)}{2}$$

We are given $N$ total bricks, and we want to find the maximum integer $k$ such that:
$$\frac{k(k + 1)}{2} \le N$$

Rewriting this as a quadratic inequality:
$$k^2 + k - 2N \le 0$$

Using the quadratic formula to find the positive root for $k$:
$$k = \frac{-1 + \sqrt{1 + 8N}}{2}$$

Since we want the maximum integer number of rows, we can take the floor of this value. Floating-point calculations with `double` or `sqrt` are sufficient for standard ranges, provided we cast the result back to an integer safely.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per test case. The solution only involves basic arithmetic operations and a square root function, which execute in constant time.
- **Space Complexity**: $\mathcal{O}(1)$ as only a few variables are used to store the input and result.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long n;
    cin >> n;
    
    // Using the quadratic formula: k = (sqrt(1 + 8*n) - 1) / 2
    long long ans = (sqrt(1.0 + 8.0 * n) - 1.0) / 2.0;
    
    cout << ans << "\n";
}

int main() {
    // Optimize standard input/output streams for performance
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