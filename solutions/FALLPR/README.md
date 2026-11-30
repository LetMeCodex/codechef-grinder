# [Fall Prevention (FALLPR)](https://www.codechef.com/problems/FALLPR)
- **Difficulty Rating**: 1297
- **Solved in**: 2 attempt(s)

## Problem Summary

The problem asks us to determine if an array $A$ of $N$ integers can be made "good" by deleting at most one element. An array is considered "good" if all of its prefix sums are non-negative. We are given $T$ test cases, and the sum of $N$ over all test cases is limited.

## Intuition & Mathematical Observation

Let $A = [A_1, A_2, \dots, A_N]$ be the given array.
Let $P$ be the prefix sum array of $A$, where $P_i = A_1 + \dots + A_i$. We define $P_0 = 0$.
An array is "good" if $P_i \ge 0$ for all $i \in [1, N]$.

The problem allows us to delete *at most one* element. This means we have two main scenarios:

1.  **Delete zero elements**: Check if the original array $A$ is already "good". If all $P_i \ge 0$ for $i \in [1, N]$, then the answer is "YES".

2.  **Delete exactly one element**: If the original array is not good, we must try deleting one element. We iterate through each possible element $A_k$ (where $k$ is 1-indexed) to delete.
    Suppose we delete $A_k$. The new array, let's call it $A'$, will be $A_1, \dots, A_{k-1}, A_{k+1}, \dots, A_N$. This new array has $N-1$ elements.
    Let $P'$ be the prefix sum array of $A'$. We need to check if $P'_j \ge 0$ for all $j \in [1, N-1]$.

    Let's analyze the prefix sums $P'_j$:

    *   **For $j < k$**: The elements $A'_1, \dots, A'_j$ are the same as $A_1, \dots, A_j$.
        So, $P'_j = P_j$.
        For the array $A'$ to be good, we must have $P_j \ge 0$ for all $j \in [1, k-1]$.
        This is equivalent to $\min(P_1, P_2, \dots, P_{k-1}) \ge 0$.
        If $k=1$ (we delete $A_1$), this condition is vacuously true as there are no elements before $A_1$.

    *   **For $j \ge k$**: The elements $A'_1, \dots, A'_j$ correspond to $A_1, \dots, A_{k-1}, A_{k+1}, \dots, A_{j+1}$ from the original array.
        So, $P'_j = (A_1 + \dots + A_{k-1}) + (A_{k+1} + \dots + A_{j+1})$.
        Using the original prefix sums:
        $P'_j = P_{k-1} + (P_{j+1} - P_k)$.
        For the array $A'$ to be good, we must have $P'_j \ge 0$ for all $j \in [k, N-1]$.
        This means $P_{k-1} + (P_{j+1} - P_k) \ge 0$ for all $j \in [k, N-1]$.
        Rearranging, we need $P_{j+1} \ge P_k - P_{k-1}$ for all $j \in [k, N-1]$.
        This is equivalent to $\min(P_{k+1}, P_{k+2}, \dots, P_N) \ge P_k - P_{k-1}$.
        Or, $P_{k-1} - P_k + \min(P_{k+1}, P_{k+2}, \dots, P_N) \ge 0$.
        If $k=N$ (we delete $A_N$), this condition is vacuously true as there are no elements after $A_N$. The prefix sums $P'_j$ for $j \in [1, N-1]$ are simply $P_1, \dots, P_{N-1}$, which are covered by the first condition.

To efficiently check these conditions for each $k \in [1, N]$, we can precompute:

1.  **Prefix minimums of $P$**: Let `prefix_min_P_actual[i]` store $\min(P_1, \dots, P_i)$. This allows us to find $\min(P_1, \dots, P_{k-1})$ in $O(1)$ time.
2.  **Suffix minimums of $P$**: Let `suffix_min_P[i]` store $\min(P_i, \dots, P_N)$. This allows us to find $\min(P_{k+1}, \dots, P_N)$ in $O(1)$ time.

**Algorithm Steps:**

1.  Compute the prefix sum array $P$ for the original array $A$. $P_0=0$, $P_i = P_{i-1} + A_i$ for $i \ge 1$.
2.  Check if the original array is good. If $\min(P_1, \dots, P_N) \ge 0$, print "YES" and terminate.
3.  Compute `prefix_min_P_actual` array: `prefix_min_P_actual[i] = min(prefix_min_P_actual[i-1], P_i)`.
4.  Compute `suffix_min_P` array: `suffix_min_P[i] = min(P_i, suffix_min_P[i+1])`. Initialize `suffix_min_P[N+1]` to a very large value.
5.  Iterate $k$ from $1$ to $N$ (representing the index of the element $A_k$ to be deleted):
    a.  Calculate `min_prefix_before_k`:
        *   If $k=1$, set `min_prefix_before_k = 0`.
        *   Else, set `min_prefix_before_k = prefix_min_P_actual[k-1]`.
    b.  Calculate `min_val_after_deletion_adjusted`:
        *   If $k=N$, set `min_val_after_deletion_adjusted = 0`.
        *   Else, set `min_val_after_deletion_adjusted = P_{k-1} - P_k + suffix_min_P[k+1]`.
    c.  If both `min_prefix_before_k >= 0` AND `min_val_after_deletion_adjusted >= 0`, then we found a valid deletion. Print "YES" and terminate.
6.  If the loop finishes without finding a valid deletion, print "NO".

## Complexity Analysis

*   **Time Complexity**:
    *   Computing prefix sums $P$: $O(N)$
    *   Checking if the original array is good: $O(N)$
    *   Computing `prefix_min_P_actual`: $O(N)$
    *   Computing `suffix_min_P`: $O(N)$
    *   Iterating through each possible deletion $A_k$ (from $k=1$ to $N$) and performing constant time checks: $O(N)$
    *   Total time complexity for a single test case is $O(N)$.
    *   Given that the sum of $N$ over all test cases is $\le 2 \cdot 10^5$, the total time complexity across all test cases is $O(\sum N)$.

*   **Space Complexity**:
    *   Storing the input array $A$: $O(N)$
    *   Storing the prefix sum array $P$: $O(N)$
    *   Storing `prefix_min_P_actual`: $O(N)$
    *   Storing `suffix_min_P`: $O(N)$
    *   Total space complexity for a single test case is $O(N)$.

## Solution Code

```cpp
#include <iostream>
#include <vector>
#include <numeric> 
#include <algorithm> 
#include <limits> 

// Function to solve a single test case
void solve() {
    int N;
    std::cin >> N;
    std::vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    // P[i] stores the prefix sum up to A[i-1] (1-indexed P, 0-indexed A)
    // P[0] = 0
    // P[i] = A[0] + ... + A[i-1]
    std::vector<long long> P(N + 1);
    P[0] = 0;
    for (int i = 0; i < N; ++i) {
        P[i+1] = P[i] + A[i];
    }

    // Check if the original array is already good
    bool original_good = true;
    for (int i = 1; i <= N; ++i) {
        if (P[i] < 0) {
            original_good = false;
            break;
        }
    }
    if (original_good) {
        std::cout << "YES\n";
        return;
    }

    // Precompute prefix minimums of P
    // prefix_min_P_actual[i] = min(P[1], ..., P[i])
    // This vector is 1-indexed from 1 to N.
    std::vector<long long> prefix_min_P_actual(N + 1);
    // N >= 2 according to constraints, so P[1] always exists.
    prefix_min_P_actual[1] = P[1];
    for (int i = 2; i <= N; ++i) {
        prefix_min_P_actual[i] = std::min(prefix_min_P_actual[i-1], P[i]);
    }
    
    // Precompute suffix minimums of P
    // suffix_min_P[i] = min(P[i], ..., P[N])
    // This vector is 1-indexed from 1 to N, with an extra element at N+1 for sentinel.
    std::vector<long long> suffix_min_P(N + 2);
    // Use a very large value as sentinel for an empty suffix minimum.
    suffix_min_P[N+1] = std::numeric_limits<long long>::max(); 
    for (int i = N; i >= 1; --i) {
        suffix_min_P[i] = std::min(P[i], suffix_min_P[i+1]);
    }

    bool possible = false;
    // Iterate through each element A_k (1-indexed k) to consider deleting it
    for (int k = 1; k <= N; ++k) { 
        // Condition 1: All prefix sums before the deleted element A_k must be non-negative.
        // These are P[1], ..., P[k-1].
        long long min_prefix_before_k;
        if (k == 1) {
            // If A_1 is deleted, there are no elements before it. Condition is vacuously true.
            min_prefix_before_k = 0; 
        } else {
            min_prefix_before_k = prefix_min_P_actual[k-1];
        }

        // Condition 2: All prefix sums after the deleted element A_k must be non-negative.
        // Let A' be the array after deleting A_k.
        // For j from k to N-1, the new prefix sum P'[j] = P[k-1] + (P[j+1] - P[k]).
        // We need P'[j] >= 0 for all such j.
        // This is equivalent to P[k-1] - P[k] + P[j+1] >= 0 for all j from k to N-1.
        // Which means P[k-1] - P[k] + min(P[k+1], ..., P[N]) >= 0.
        long long min_val_after_deletion_adjusted;
        if (k == N) {
            // If A_N is deleted, the new array is A_1, ..., A_{N-1}.
            // Its prefix sums are P[1], ..., P[N-1].
            // The condition for these is already covered by min_prefix_before_k (which is prefix_min_P_actual[N-1]).
            // So, the "after deletion" part is vacuously true.
            min_val_after_deletion_adjusted = 0; 
        } else {
            min_val_after_deletion_adjusted = P[k-1] - P[k] + suffix_min_P[k+1];
        }
        
        if (min_prefix_before_k >= 0 && min_val_after_deletion_adjusted >= 0) {
            possible = true;
            break; // Found a valid deletion, no need to check further
        }
    }

    if (possible) {
        std::cout << "YES\n";
    } else {
        std::cout << "NO\n";
    }
}

int main() {
    // Fast I/O
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
```