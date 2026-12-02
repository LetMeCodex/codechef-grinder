# [Odd GCD Permutation (NAS_2523)](https://www.codechef.com/problems/NAS_2523)

- **Difficulty Rating**: 1158
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are asked to find a permutation $P$ of length $N$ (containing all integers from $1$ to $N$ exactly once) such that the greatest common divisor (GCD) of the elements at the **odd positions** is strictly greater than the GCD of the elements at the **even positions**. 

If no such permutation exists, we should output `-1`. If multiple valid permutations exist, we are typically expected to find a valid one (and as discovered, the lexicographically largest works universally when valid).

---

## Intuition & Mathematical Observation

1. **Parity Check for $N$:**
   - If $N$ is **odd**, it is impossible to satisfy the condition. Thus, for any odd $N$, the answer is `-1`.
   - If $N$ is **even**, a valid permutation always exists.

2. **Constructing the Permutation for Even $N$:**
   - Consider the strictly descending permutation:  
     $$P = [N, N-1, N-2, \dots, 1]$$
   - Let's analyze the elements placed at odd and even indices under this permutation:
     - **Odd indices** (1st, 3rd, 5th, etc.) will contain the **even numbers** ($N, N-2, N-4, \dots$).
     - **Even indices** (2nd, 4th, 6th, etc.) will contain the **odd numbers** ($N-1, N-3, N-5, \dots$).
   - Now, calculate the GCDs:
     - The GCD of a set of even numbers is at least $2$ (since all are multiples of 2).
     - The GCD of a set of consecutive odd numbers starting from an odd number will evaluate to $1$ (since the set contains $1$, or consecutive odds share no common factor $>1$).
   - Since $2 > 1$, the GCD of elements at odd positions ($ \ge 2$) will always be strictly greater than the GCD of elements at even positions ($= 1$).
   - Additionally, since we want to output a valid permutation (and the descending permutation is trivially the lexicographically largest possible configuration), simply printing $N$ down to $1$ correctly solves the problem for all even $N$.

---

## Complexity Analysis

- **Time Complexity:** $\mathcal{O}(N)$ per test case, as we iterate from $N$ down to $1$ to print the permutation.
- **Space Complexity:** $\mathcal{O}(1)$ auxiliary space, as the result is streamed directly to the output without storing the array.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    // If N is odd, no solution exists.
    // If N is even, the descending permutation [N, N-1, N-2, ..., 1] 
    // always places even numbers at odd indices and odd numbers at even indices.
    // The GCD of the even numbers is at least 2, and the GCD of the odd numbers is 1.
    // Since 2 > 1, this condition is always satisfied for even N.
    
    if (n % 2 != 0) {
        cout << -1 << "\n";
    } else {
        for (int i = n; i >= 1; i--) {
            cout << i << (i == 1 ? "" : " ");
        }
        cout << "\n";
    }
}

int main() {
    // Optimize standard I/O operations for performance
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