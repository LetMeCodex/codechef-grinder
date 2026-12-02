# [Sum to 0 (SUM0)](https://www.codechef.com/problems/SUM0)

- **Difficulty Rating**: 1023
- **Solved in**: 1 attempt(s)

## Problem Summary
The problem asks us to construct an array of $N$ non-zero integers such that the sum of all elements in the array equals $0$. If it is impossible to construct such an array for a given $N$, we need to output `-1`.

## Intuition & Mathematical Observation
To solve this problem, we can analyze the parity and value of $N$:
1. **$N = 1$**: Since all elements must be non-zero, a single element cannot sum to $0$. Thus, for $N = 1$, the answer is `-1`.
2. **Even $N$**: If $N$ is even, we can easily balance the sum by alternating between `1` and `-1` for $N$ times (i.e., $N/2$ pairs of `1` and `-1`). The total sum will be $1 + (-1) + 1 + (-1) + \dots = 0$.
3. **Odd $N$ ($N \ge 3$)**: If $N$ is odd, we need an odd number of non-zero elements to sum to $0$. We can handle this by starting with a specific set of three numbers that sum to $0$, such as `3`, `-2`, and `-1` (since $3 - 2 - 1 = 0$). For the remaining $N - 3$ elements (which will be an even count), we can simply append alternating `1` and `-1` pairs.

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, as we iterate $N$ times to print the $N$ integers.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, since we print the results directly without storing the array in memory.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    // A single element cannot sum to 0 using non-zero values.
    if (n == 1) {
        cout << -1 << "\n";
        return;
    }
    
    // If N is even, we can pair 1 and -1 (or any x and -x) N/2 times.
    // For example: 1, -1, 1, -1, ...
    if (n % 2 == 0) {
        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0) {
                cout << 1 << " ";
            } else {
                cout << -1 << " ";
            }
        }
        cout << "\n";
    } 
    // If N is odd (and N >= 3), we can use: 3, -2, -1, followed by pairs of (1, -1).
    // Sum = 3 - 2 - 1 + 0 = 0.
    else {
        cout << 3 << " " << -2 << " " << -1 << " ";
        for (int i = 0; i < n - 3; ++i) {
            if (i % 2 == 0) {
                cout << 1 << " ";
            } else {
                cout << -1 << " ";
            }
        }
        cout << "\n";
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