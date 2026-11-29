# [Equivalent Exchange (EQEXCH)](https://www.codechef.com/problems/EQEXCH)
- **Difficulty Rating**: 1019
- **Solved in**: 2 attempt(s)

## Problem Summary

The problem asks us to determine if it's possible to choose an initial number of red stones, `X`, for a shop such that two conditions are always met throughout `N` trades:
1. The number of red stones in the shop never drops below 0.
2. The number of red stones in the shop never exceeds `K` (the shop's maximum capacity).

The initial number of red stones `X` must also be within the range `0 <= X <= K`. Each trade `A_i` represents a change in the number of red stones: if `A_i` is positive, the shop gains `A_i` stones; if `A_i` is negative, the shop loses `|A_i|` stones.

## Intuition & Mathematical Observation

Let `X` be the initial number of red stones in the shop.
After `j` trades, the total change in the number of red stones is `S_j = A_1 + A_2 + ... + A_j`.
The number of red stones in the shop after `j` trades will be `X + S_j`.
We also consider the state before any trades, where `j=0`, and `S_0 = 0`. In this state, the number of red stones is `X + S_0 = X`.

The problem imposes two constraints that must hold for all `j` from `0` to `N` (inclusive of `S_0`):
1.  **Non-negativity**: The number of red stones must always be non-negative.
    `X + S_j >= 0`
    This implies `X >= -S_j`.
    Since this must hold for *all* `j`, `X` must be greater than or equal to the maximum of all `-S_j`. This is equivalent to `X >= -min(S_j)`.
    Let `min_prefix_sum = min(S_0, S_1, ..., S_N)`. Then, `X >= -min_prefix_sum`.

2.  **Capacity Limit**: The number of red stones must not exceed `K`.
    `X + S_j <= K`
    This implies `X <= K - S_j`.
    Since this must hold for *all* `j`, `X` must be less than or equal to the minimum of all `K - S_j`. This is equivalent to `X <= K - max(S_j)`.
    Let `max_prefix_sum = max(S_0, S_1, ..., S_N)`. Then, `X <= K - max_prefix_sum`.

In summary, we need to find an integer `X` such that:
*   `0 <= X <= K` (given by the problem statement for `X`)
*   `X >= -min_prefix_sum` (from non-negativity constraint)
*   `X <= K - max_prefix_sum` (from capacity limit constraint)

Combining these, the effective lower bound for `X` is `required_min_X = max(0, -min_prefix_sum)`.
The effective upper bound for `X` is `required_max_X = min(K, K - max_prefix_sum)`.

A valid integer `X` exists if and only if `required_min_X <= required_max_X`. If this condition holds, we print "Yes"; otherwise, we print "No".

To implement this, we iterate through the `N` trades, maintaining `current_sum` (which represents `S_j`), `min_prefix_sum`, and `max_prefix_sum`. We initialize `current_sum`, `min_prefix_sum`, and `max_prefix_sum` to `0` to correctly account for `S_0 = 0`.

## Complexity Analysis

*   **Time Complexity**: $O(N)$ per test case.
    The solution iterates through the `N` trades once to calculate `min_prefix_sum` and `max_prefix_sum`. All other operations (initialization, final calculations for bounds, and comparison) are constant time. Since there are `T` test cases, the total time complexity is $O(T \cdot N)$. Given $T \le 1000$ and $N \le 100$, the maximum operations would be around $1000 \times 100 = 10^5$, which is very efficient and well within typical time limits.

*   **Space Complexity**: $O(1)$.
    The solution uses a fixed number of integer variables (`N`, `K`, `current_sum`, `min_prefix_sum`, `max_prefix_sum`, `A_i`, `T`). No arrays or dynamic data structures are used to store the `A_i` values. Therefore, the space complexity is constant, regardless of the input size.

## Solution Code

```cpp
#include <iostream> // Required for std::cin, std::cout
#include <algorithm> // Required for std::min, std::max

// Function to solve a single test case
void solve() {
    int N; // Number of trades
    int K; // Total number of stones the shop can hold (int is sufficient as K <= 1000)
    std::cin >> N >> K;
    
    // current_sum tracks S_j = sum(A_1 to A_j)
    // min_prefix_sum tracks min(S_0, S_1, ..., S_N)
    // max_prefix_sum tracks max(S_0, S_1, ..., S_N)
    // Initialize with S_0 = 0. All these can be int as max value is 100*100 = 10000.
    int current_sum = 0;
    int min_prefix_sum = 0; 
    int max_prefix_sum = 0;
    
    // Iterate through each customer's trade parameter A_i
    for (int i = 0; i < N; ++i) {
        int A_i;
        std::cin >> A_i;
        current_sum += A_i; // Update current prefix sum
        
        // Update minimum and maximum prefix sums encountered so far
        min_prefix_sum = std::min(min_prefix_sum, current_sum);
        max_prefix_sum = std::max(max_prefix_sum, current_sum);
    }
    
    // We need to find an initial number of red stones X (0 <= X <= K)
    // such that 0 <= X + S_j <= K for all j from 0 to N.
    //
    // From X + S_j >= 0, we get X >= -S_j.
    // This must hold for all S_j, so X >= max(-S_j) = -min(S_j).
    // So, X must be at least -min_prefix_sum.
    int lower_bound_for_X_from_red_non_negative = -min_prefix_sum;
    
    // From X + S_j <= K, we get X <= K - S_j.
    // This must hold for all S_j, so X <= min(K - S_j) = K - max(S_j).
    // So, X must be at most K - max_prefix_sum.
    int upper_bound_for_X_from_blue_non_negative = K - max_prefix_sum;
    
    // Additionally, X itself must be between 0 and K (inclusive).
    // Combining all conditions:
    // X >= 0
    // X <= K
    // X >= lower_bound_for_X_from_red_non_negative
    // X <= upper_bound_for_X_from_blue_non_negative
    
    // The effective minimum X required is the maximum of 0 and lower_bound_for_X_from_red_non_negative.
    int required_min_X = std::max(0, lower_bound_for_X_from_red_non_negative);
    
    // The effective maximum X allowed is the minimum of K and upper_bound_for_X_from_blue_non_negative.
    int required_max_X = std::min(K, upper_bound_for_X_from_blue_non_negative);
    
    // If the required minimum X is less than or equal to the required maximum X,
    // then there exists at least one valid integer X.
    if (required_min_X <= required_max_X) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    int T; // Number of test cases
    std::cin >> T;
    while (T--) {
        solve(); // Solve each test case
    }
    
    return 0;
}
```