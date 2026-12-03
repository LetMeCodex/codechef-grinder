# [Positive AND (POSAND)](https://www.codechef.com/problems/POSAND)

- **Difficulty Rating**: -1
- **Solved in**: 2 attempt(s)

---

## Problem Summary
Given an integer $N$, we need to find a permutation $P$ of the first $N$ positive integers $(1, 2, \dots, N)$ such that the bitwise AND of every adjacent pair in the permutation is strictly positive. That is, for all $1 \le i < N$, $P_i \ \& \ P_{i+1} > 0$. If no such permutation exists, we should output `-1`.

---

## Intuition & Mathematical Observation

1. **Edge Case ($N = 1$)**: 
   - A single element permutation `{1}` trivially satisfies the condition.

2. **Powers of 2 ($N > 1$)**: 
   - If $N$ is a power of 2 (e.g., $2, 4, 8, 16, \dots$), it is **impossible** to construct such a permutation. This is because any power of 2 has only a single set bit in its binary representation. To ensure the bitwise AND with any other number is positive, that other number must share the same set bit. By the Pigeonhole Principle, when dealing with powers of 2 up to $N$, we run out of numbers to pair correctly without resulting in a `0` bitwise AND with at least one power of 2. Thus, for any power of 2 greater than 1, the answer is `-1`.

3. **Small Valid Cases ($N = 3$)**:
   - For $N = 3$, the permutation `2 3 1` works because:
     - $2 \ \& \ 3 = 2 > 0$
     - $3 \ \& \ 1 = 1 > 0$

4. **General Case ($N \ge 5$)**:
   - We can always start the sequence with a fixed valid block for $N = 5$: `2 3 1 5 4`.
     - $2 \ \& \ 3 = 2$
     - $3 \ \& \ 1 = 1$
     - $1 \ \& \ 5 = 1$
     - $5 \ \& \ 4 = 4$
   - For numbers $i$ from $6$ to $N$:
     - If $i$ is a **power of 2**, we swap it with the next number ($i + 1$) and print them as `i+1` followed by `i`, then increment our loop counter by 2. This prevents a power of 2 from being isolated in a way that creates a zero-AND condition.
     - If $i$ is **not** a power of 2, we simply print $i$ normally.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case. We iterate from $6$ to $N$ at most once, performing constant-time operations and bit checks at each step.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, as we directly print the result without storing the permutation in an extra array.

---

## Solution Code

```cpp
#include <iostream>
#include <vector>

using namespace std;

// Function to check if a number is a power of 2
bool isPowerOfTwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

void solve() {
    int n;
    cin >> n;

    // If N is 1, the permutation is just {1}
    if (n == 1) {
        cout << 1 << "\n";
        return;
    }

    // If N is a power of 2 greater than 1, it's impossible
    if (isPowerOfTwo(n)) {
        cout << -1 << "\n";
        return;
    }

    // Base case for N = 3
    if (n == 3) {
        cout << "2 3 1\n";
        return;
    }

    // For N >= 5
    cout << "2 3 1 5 4";
    
    int i = 6;
    while (i <= n) {
        if (isPowerOfTwo(i)) {
            // If i is a power of 2, we print i+1 then i
            cout << " " << i + 1 << " " << i;
            i += 2;
        } else {
            cout << " " << i;
            i++;
        }
    }
    cout << "\n";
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