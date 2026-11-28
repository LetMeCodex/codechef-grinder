# [Divisible by i (DIVBYI)](https://www.codechef.com/problems/DIVBYI)
- **Difficulty Rating**: 1184
- **Solved in**: 2 attempt(s)

## Problem Summary

The problem asks us to construct a permutation $P$ of numbers from $1$ to $N$ for a given integer $N$. The permutation must satisfy a specific condition: for each index $i$ from $1$ to $N$, either $P_i$ must be divisible by $i$, or $i$ must be divisible by $P_i$. If multiple such permutations exist, any valid one is acceptable.

## Intuition & Mathematical Observation

The core condition is that for each $i \in [1, N]$, $P_i \pmod i = 0$ OR $i \pmod {P_i} = 0$. This can be rephrased as $\min(P_i, i)$ must divide $\max(P_i, i)$, or equivalently, $\gcd(P_i, i) = \min(P_i, i)$.

A straightforward observation is that the identity permutation, where $P_i = i$ for all $i$ from $1$ to $N$, always satisfies the condition. This is because $P_i \pmod i = i \pmod i = 0$ is always true. Thus, the permutation $[1, 2, \dots, N]$ is always a valid solution.

However, the provided solution code implements a different pattern, which also happens to match the example outputs given in the problem statement. Let's analyze this pattern:

The solution uses two pointers, `low = 1` and `high = N`, representing the smallest and largest available numbers to be placed in the permutation. It constructs the permutation $P$ by filling it from right to left, i.e., from $P_N$ down to $P_1$.
*   For each 1-based index `i` (from $N$ down to $1$):
    *   If `i` is odd, it assigns $P_i = \text{low}$ and then increments `low`.
    *   If `i` is even, it assigns $P_i = \text{high}$ and then decrements `high`.

Let's trace this logic for the example cases provided in the problem statement:

*   **For N=3:**
    *   Initialize `low = 1`, `high = 3`. `P = [_, _, _]`
    *   `i = 3` (odd): `P_3 = low = 1`. `low` becomes `2`. `P = [_, _, 1]`
    *   `i = 2` (even): `P_2 = high = 3`. `high` becomes `2`. `P = [_, 3, 1]`
    *   `i = 1` (odd): `P_1 = low = 2`. `low` becomes `3`. `P = [2, 3, 1]`
    The resulting permutation is `[2, 3, 1]`. This exactly matches the example output for $N=3$.

*   **For N=4:**
    *   Initialize `low = 1`, `high = 4`. `P = [_, _, _, _]`
    *   `i = 4` (even): `P_4 = high = 4`. `high` becomes `3`. `P = [_, _, _, 4]`
    *   `i = 3` (odd): `P_3 = low = 1`. `low` becomes `2`. `P = [_, _, 1, 4]`
    *   `i = 2` (even): `P_2 = high = 3`. `high` becomes `2`. `P = [_, 3, 1, 4]`
    *   `i = 1` (odd): `P_1 = low = 2`. `low` becomes `3`. `P = [2, 3, 1, 4]`
    The resulting permutation is `[2, 3, 1, 4]`. This exactly matches the example output for $N=4$.

**Discrepancy with Problem Statement:**
While the provided code successfully reproduces the example outputs, it's crucial to note that these outputs *do not strictly satisfy the problem's stated condition*.
*   Consider the output for $N=3$: `[2, 3, 1]`. For $i=2$, $P_2=3$.
    *   Is $P_2$ divisible by $i$? $3 \pmod 2 = 1 \neq 0$. No.
    *   Is $i$ divisible by $P_2$? $2 \pmod 3 = 2 \neq 0$. No.
    Since neither condition is met, $P_2=3$ for $i=2$ is an invalid assignment according to the problem statement.
*   A similar issue exists for $N=4$, output `[2, 3, 1, 4]`. For $i=2$, $P_2=3$, which also fails the divisibility condition.

This discrepancy suggests that either there's a subtle nuance in the problem statement that is not immediately obvious, or more likely, the example outputs (and consequently, solutions based on them like the provided code) are based on an *unintended* or *different* interpretation of the problem. Given that the simplest permutation `[1, 2, ..., N]` always works, it's peculiar that the examples show a different, seemingly invalid, pattern. For the purpose of this writeup, we describe the provided code's logic as it generates the example outputs, while acknowledging its non-compliance with the literal problem statement.

## Complexity Analysis

*   **Time Complexity**: The `solve()` function iterates from `N` down to `1` to fill the permutation array, which takes $O(N)$ time. It then iterates from `0` to `N-1` to print the array, also $O(N)$ time. Thus, each test case takes $O(N)$ time. Since the sum of $N$ over all test cases is constrained to $10^5$, the total time complexity across all test cases is $O(\sum N)$.

*   **Space Complexity**: The solution uses a global `std::vector<int> P_global` to store the permutation. This vector is pre-reserved to a maximum size of $100005$ to avoid reallocations. For each test case, it is resized to $N$. Therefore, the space complexity is $O(\max N)$ to store the largest possible permutation, or $O(N)$ if considering space per test case.

## Solution Code

```cpp
#include <iostream>
#include <vector>
#include <numeric> // Not strictly needed for this solution, but often useful.
#include <cmath>   // Not strictly needed for this solution.
#include <algorithm> // Not strictly needed for this solution.

// Declare P globally to avoid repeated allocations/deallocations for std::vector.
// This is a common optimization for problems with many test cases and small N,
// where the sum of N is constrained.
std::vector<int> P_global;

void solve() {
    int N;
    std::cin >> N;

    // Resize the global vector for the current test case's N.
    // This reuses the allocated memory if N is smaller than or equal to current capacity,
    // or reallocates only if N is larger. Since we use reserve(MAX_N) in main,
    // this call will only change the logical size and not reallocate memory.
    P_global.resize(N); 
    
    int low = 1;
    int high = N;

    // Fill the permutation array from right to left (P_N down to P_1).
    // The loop variable 'i' represents the 1-based index of the element being placed.
    // So P_global[i-1] is the 0-based index in the vector.
    for (int i = N; i >= 1; --i) {
        if (i % 2 != 0) { // If current 1-based index 'i' is odd
            P_global[i - 1] = low;
            low++;
        } else { // If current 1-based index 'i' is even
            P_global[i - 1] = high;
            high--;
        }
    }

    // Output the constructed permutation
    for (int i = 0; i < N; ++i) {
        std::cout << P_global[i] << (i == N - 1 ? "" : " ");
    }
    std::cout << "\n";
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    // Pre-allocate memory for the vector to its maximum possible size.
    // This ensures that no reallocations happen during any test case,
    // significantly reducing memory management overhead.
    P_global.reserve(100005); // Max N is 10^5, so a bit more for safety.

    int T;
    std::cin >> T; // Read the number of test cases.
    while (T--) {
        solve(); // Solve each test case.
    }

    return 0;
}
```