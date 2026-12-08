# [Dividing Candies (DIVKIDS)](https://www.codechef.com/problems/DIVKIDS)

- **Difficulty Rating**: 845
- **Solved in**: 2 attempt(s)

## Problem Summary
We are given $n$ candy packets, where each packet contains a certain number of candies represented by an array $A$. We are also given an integer $x$. We need to find the **maximum** number of candies in a single packet such that the number of candies in that packet is **divisible** by $x$. If no such packet exists, the answer should be $0$.

---

## Intuition & Mathematical Observation
1. **Divisibility Check**: A packet with $a$ candies can be divided equally among $x$ kids without any remainder if and only if $a$ is a multiple of $x$, i.e., `a % x == 0`.
2. **Maximization**: We need to check this condition for all given packets and keep track of the largest valid value of $a$.
3. **Default Case**: If none of the packets satisfy the divisibility condition, our initialized maximum value ($0$) will be printed, which aligns with the problem requirements.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(n)$ per test case, where $n$ is the number of candy packets. We iterate through the array of size $n$ once, performing constant-time modulo and comparison operations.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, as we process each packet on the fly without storing the entire array in memory.

---

## Solution Code

```cpp
#include <iostream>
#include <algorithm>

using namespace std;

void solve() {
    int n, x;
    cin >> n >> x;
    int max_candies = 0;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        if (a % x == 0) {
            max_candies = max(max_candies, a);
        }
    }
    cout << max_candies << "\n";
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
```