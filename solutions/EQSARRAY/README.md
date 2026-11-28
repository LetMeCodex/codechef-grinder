# [Nahaane Jaa (EQSARRAY)](https://www.codechef.com/problems/EQSARRAY)
- **Difficulty Rating**: 1280
- **Solved in**: 3 attempt(s)

## Problem Summary

You are given an array `A` of `N` integers and an integer `K`. You can perform an operation any number of times:
1. Choose two indices `L` and `R` such that `0 <= L <= R < N`.
2. Let `M = (L + R) / 2` (integer division).
3. If `A[M] == K`, then you can change `A[L]` to `K` and `A[R]` to `K`.

The goal is to determine if it is possible to make the element at index `(N-1)/2` equal to `K`. The problem statement also notes that if `A[(N-1)/2]` can be made `K`, then the entire array can be made `K`.

## Intuition & Mathematical Observation

The core of the problem lies in understanding how the value `K` "spreads" through the array. If `A[M]` is `K`, it can make `A[L]` and `A[R]` equal to `K`. The key relationship is `M = (L + R) / 2`. This implies that `L + R` can be either `2M` or `2M + 1`.

Given an index `M` where `A[M] == K`, what is the maximum range `[L_M, R_M]` of indices that can be made `K` in a single operation using `M` as the middle element?
We know `0 <= L <= M <= R < N`.
1.  If `L + R = 2M`:
    *   To minimize `L`, we maximize `R`. The maximum `R` is `N-1`. So `L = 2M - (N-1)`.
    *   To maximize `L`, we set `L = M`. Then `R = M`.
    So, `L` can range from `max(0, 2M - (N-1))` to `M`.
2.  If `L + R = 2M + 1`:
    *   To minimize `L`, we maximize `R`. The maximum `R` is `N-1`. So `L = 2M + 1 - (N-1)`.
    *   To maximize `L`, we set `L = M`. Then `R = M + 1`.
    So, `L` can range from `max(0, 2M + 1 - (N-1))` to `M`.

Combining these, if `A[M]` is `K`, it can make any `A[i]` equal to `K` where `i` is in the range `[max(0, 2M - (N-1)), min(N-1, 2M + 1)]`. Let's denote this range as `[L_p, R_p]` for a given `p`.

This problem can be modeled as a reachability problem on a graph. Each index `i` is a node. If `A[i]` is `K`, it can "activate" other nodes in its range `[L_i, R_i]`. If a node `j` becomes `K`, it can then activate its own range `[L_j, R_j]`. We start with all indices `i` where `A[i] == K` initially, and we want to know if the target index `(N-1)/2` can eventually be activated.

This is a classic Breadth-First Search (BFS) scenario:
1.  Initialize a boolean array `is_K_reachable` to track which indices can become `K`.
2.  Initialize a queue `Q` with all indices `i` where `A[i] == K`. Mark these as `is_K_reachable[i] = true`.
3.  While `Q` is not empty:
    a.  Dequeue an index `p`.
    b.  Calculate its effective range `[L_p, R_p]`.
    c.  For every index `j` in `[L_p, R_p]`: if `is_K_reachable[j]` is `false`, mark it `true` and enqueue `j`.

A naive iteration through `[L_p, R_p]` for each `p` can lead to an `O(N^2)` time complexity in the worst case, which is too slow for `N = 2 * 10^5`. To optimize this, we can use a Disjoint Set Union (DSU) data structure.

**DSU Optimization:**
We maintain a `next_unmarked` array (acting as DSU parent pointers). `next_unmarked[i]` stores the smallest index `j >= i` that has not yet been marked `K`.
-   Initially, `next_unmarked[i] = i` for all `i` from `0` to `N-1`, and `next_unmarked[N] = N` (a sentinel value).
-   When an index `i` becomes `K_reachable` (i.e., `is_K_reachable[i]` becomes `true`), we "mark" it in the DSU by setting `next_unmarked[i] = find_unmarked(i + 1, N)`. This effectively merges `i` with the next available unmarked index, so any future `find_unmarked(i)` call will skip `i`.
-   The `find_unmarked(i, N)` function (with path compression) returns the smallest index `j >= i` that is currently unmarked.

Using this DSU, the BFS loop becomes:
1.  When `p` is dequeued, calculate `L_p` and `R_p`.
2.  Start iterating from `curr = find_unmarked(L_p, N)`.
3.  While `curr <= R_p`:
    a.  `curr` is a newly reachable index. Mark `is_K_reachable[curr] = true`, enqueue `curr`.
    b.  Update DSU: `next_unmarked[curr] = find_unmarked(curr + 1, N)`. This marks `curr` as processed.
    c.  Move to the next unmarked index in the range: `curr = find_unmarked(curr, N)`. (This `find_unmarked(curr)` is important because `curr` itself has just been marked, so we need to find the *next* unmarked element after it).

Finally, after the BFS completes, we check `is_K_reachable[(N-1)/2]`.

The observation that `A[(N-1)/2]` can make the entire array `K` is also crucial. If `M_{target} = (N-1)/2`, then `L_{M_{target}} = \max(0, 2 \cdot M_{target} - (N-1))` and `R_{M_{target}} = \min(N-1, 2 \cdot M_{target} + 1)`.
For any `N`, `2 \cdot M_{target} - (N-1)` will always be `0` or `-1`, so `L_{M_{target}}` will be `0`.
Similarly, `2 \cdot M_{target} + 1` will always be `N-1` or `N`, so `R_{M_{target}}` will be `N-1`.
This means if `A[(N-1)/2]` becomes `K`, it can indeed make the entire array `[0, N-1]` equal to `K` in one step. Thus, our goal of checking only `A[(N-1)/2]` is sufficient.

## Complexity Analysis

-   **Time Complexity**:
    -   Initialization (reading input, `is_K_reachable`, `Q`, `next_unmarked` DSU setup): `O(N)` for array operations and `O(N \alpha(N))` for initial DSU operations (where `\alpha` is the inverse Ackermann function, practically a small constant).
    -   BFS Loop: Each index `i` is enqueued and dequeued at most once. When an index `p` is dequeued, it performs DSU `find` operations to iterate through its range `[L_p, R_p]`. Each time a new index `curr` is found and marked `K_reachable`, it involves a DSU `find` and a DSU "union" (by updating `next_unmarked[curr]`). The total number of DSU operations (finds and unions) over `N` elements is `O(N \alpha(N))`.
    -   Therefore, the total time complexity per test case is **$O(N \alpha(N))$**.
    -   Given `T` test cases, the total time complexity is **$O(T \cdot N \alpha(N))$**. With `N=2 \cdot 10^5` and `T=10`, this is efficient enough.

-   **Space Complexity**:
    -   `A`: `O(N)` for storing the input array.
    -   `is_K_reachable`: `O(N)` for the boolean array.
    -   `Q`: `O(N)` in the worst case (all elements in the queue).
    -   `next_unmarked`: `O(N)` for the DSU parent array.
    -   Total space complexity is **$O(N)$**.

## Solution Code

```cpp
#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <queue>

// DSU parent array. It's global to avoid reallocating for each test case,
// but must be re-initialized per test case.
std::vector<int> next_unmarked;

// Find function for DSU: returns the smallest index j >= i that is not yet marked K.
// N is passed to handle the sentinel value correctly.
int find_unmarked(int i, int N) {
    if (i >= N) { // Base case: if we go past N-1, return N (sentinel)
        return N;
    }
    if (next_unmarked[i] == i) { // If i is its own parent, it's the smallest unmarked index >= i
        return i;
    }
    // Path compression: make i point directly to the representative
    return next_unmarked[i] = find_unmarked(next_unmarked[i], N);
}

void solve() {
    int N;
    long long K;
    std::cin >> N >> K;
    std::vector<long long> A(N);
    
    std::vector<bool> is_K_reachable(N, false);
    std::queue<int> Q;

    // Initialize DSU parent array for the current test case.
    // next_unmarked[i] = i means i is currently unmarked.
    // next_unmarked[N] is a sentinel, indicating no more indices.
    next_unmarked.assign(N + 1, 0); // Resize and initialize with 0s
    std::iota(next_unmarked.begin(), next_unmarked.end(), 0); // Set next_unmarked[i] = i

    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
        if (A[i] == K) {
            if (!is_K_reachable[i]) { // Only process if not already marked
                is_K_reachable[i] = true;
                Q.push(i);
                // Mark 'i' as processed in DSU. Its 'next_unmarked' should point to the next unmarked index after 'i'.
                // This effectively "unions" 'i' with 'i+1' in terms of reachability.
                next_unmarked[i] = find_unmarked(i + 1, N);
            }
        }
    }

    // The global middle index we need to make K to make the entire array K.
    int m_full_0based = (N - 1) / 2;

    while (!Q.empty()) {
        int p = Q.front();
        Q.pop();

        // Calculate the maximum range [L_p, R_p] that A[p] can make K in one step
        // by being the middle element.
        // Condition: 2*p <= L_0 + R_0 <= 2*p + 1 (for 0-indexed L_0, R_0)
        int L_p = std::max(0, 2 * p - (N - 1));
        int R_p = std::min(N - 1, 2 * p + 1);

        // Iterate through the range [L_p, R_p] and mark newly reachable indices.
        // Use DSU to jump over already marked indices efficiently.
        int curr = find_unmarked(L_p, N);
        while (curr <= R_p) {
            // 'curr' is a newly reachable index
            is_K_reachable[curr] = true;
            Q.push(curr);
            
            // Mark 'curr' as processed in DSU. Its 'next_unmarked' should point to the next unmarked index after 'curr'.
            next_unmarked[curr] = find_unmarked(curr + 1, N);
            
            // Move to the next unmarked index in the range
            curr = find_unmarked(curr, N);
        }
    }

    if (is_K_reachable[m_full_0based]) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T; // Read the number of test cases
    while (T--) {
        solve(); // Solve each test case
    }
    return 0;
}
```