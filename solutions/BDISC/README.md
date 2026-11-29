# [Bulk Discount (BDISC)](https://www.codechef.com/problems/BDISC)
- **Difficulty Rating**: 1138
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks us to calculate the minimum possible total cost of `N` items after applying discounts. We are given `N` items, each with an initial cost `A_i`. We also have `N` unique discount coupons: one coupon for `0` units, one for `1` unit, one for `2` units, ..., up to one for `N-1` units. Each coupon must be used exactly once on exactly one item. The final cost of any item cannot be less than `0`.

## Intuition & Mathematical Observation

To minimize the total cost, we want to maximize the total discount applied. This means we should try to apply larger discounts to items that have larger initial costs, as this will lead to a greater reduction in their price (or bring them closer to 0).

Let's formalize this. Suppose we have two items with costs `C1` and `C2`, where `C1 <= C2`. We also have two distinct discounts `D1` and `D2`, where `D1 < D2`.
We want to decide whether to pair `(C1, D1)` and `(C2, D2)`, or `(C1, D2)` and `(C2, D1)`.
The total cost contribution for the first pairing is `max(0, C1 - D1) + max(0, C2 - D2)`.
The total cost contribution for the second pairing is `max(0, C1 - D2) + max(0, C2 - D1)`.

Consider the sum of the actual reductions if we ignore the `max(0, ...)` constraint:
`C1 - D1 + C2 - D2` vs `C1 - D2 + C2 - D1`. These sums are identical.
However, the `max(0, ...)` constraint is crucial. To minimize the sum `sum(max(0, A_i - D_j))`, we want to make `A_i - D_j` as small as possible, ideally zero or negative, for as many terms as possible. This is achieved by pairing larger `A_i` values with larger `D_j` values.

This is a classic greedy strategy problem, often related to the rearrangement inequality. If we have two sequences, `A` and `D`, sorting both sequences in the same order (both ascending or both descending) and then pairing elements at corresponding indices will minimize the sum of products `sum(A_i * D_i)` or, in our case, `sum(f(A_i, D_i))` where `f(x,y) = max(0, x-y)`.

Therefore, the optimal strategy is:
1.  Sort the item costs `A_i` in non-decreasing (ascending) order. Let the sorted costs be `A[0], A[1], ..., A[N-1]`.
2.  Assign the smallest discount (`0`) to the smallest item cost (`A[0]`).
3.  Assign the next smallest discount (`1`) to the next smallest item cost (`A[1]`).
4.  Continue this pattern: assign the discount `i` to the item `A[i]` (after sorting).

For each item `A[i]` (in the sorted list), its final cost will be `max(0LL, A[i] - i)`. We sum these final costs to get the minimum total cost. The `0LL` ensures that `0` is treated as a `long long` to prevent potential type issues with `A[i] - i` which is also `long long`.

## Complexity Analysis

*   **Time Complexity**:
    *   Reading `N` item costs: $O(N)$
    *   Sorting the `std::vector<long long> A`: $O(N \log N)$
    *   Iterating through the sorted vector to calculate the total cost: $O(N)$
    *   The dominant operation for a single test case is sorting. Thus, for one test case, the time complexity is $O(N \log N)$.
    *   Since there are `T` test cases, the total time complexity is $O(T \cdot N \log N)$.

*   **Space Complexity**:
    *   Storing `N` item costs in `std::vector<long long> A`: $O(N)$
    *   Other variables (`N`, `total_cost`, loop counters, `T`) use $O(1)$ space.
    *   Therefore, the space complexity for a single test case is $O(N)$.

## Solution Code

```cpp
#include <iostream> // Required for std::cin, std::cout
#include <vector>   // Required for std::vector
#include <algorithm> // Required for std::sort, std::max

// Function to solve a single test case
void solve() {
    int N;
    std::cin >> N; // Read the number of items

    // Use std::vector to store item costs.
    // Using long long for A_i to be safe, although int would suffice for individual values up to 10^9.
    // The sum of costs definitely requires long long, as N * max(A_i) can be 10^5 * 10^9 = 10^14.
    std::vector<long long> A(N); 
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i]; // Read each item's cost
    }

    // The core idea: to minimize the total cost, we should apply larger discounts
    // to items with larger initial costs. This is achieved by sorting the items
    // in non-decreasing order and applying discounts 0, 1, 2, ..., N-1 sequentially.
    // The smallest item gets a discount of 0, the second smallest gets a discount of 1, and so on.
    std::sort(A.begin(), A.end());

    long long total_cost = 0; // Initialize total cost to 0. This must be long long.

    // Iterate through the sorted items and calculate their discounted costs.
    for (int i = 0; i < N; ++i) {
        // The i-th item in the sorted list (0-indexed) receives a discount of 'i'.
        // The cost of an item cannot fall below 0, so we use std::max(0LL, ...).
        // 0LL ensures that 0 is treated as a long long literal for the comparison.
        total_cost += std::max(0LL, A[i] - i);
    }

    std::cout << total_cost << "\n"; // Output the minimum total cost
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // std::ios_base::sync_with_stdio(false) unties C++ streams from C standard streams.
    // std::cin.tie(NULL) prevents std::cout from flushing before std::cin reads input.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T; // Read the number of test cases
    while (T--) {
        solve(); // Solve each test case
    }

    return 0; // Indicate successful execution
}
```