# [Temperature Balance (TEMPBAL)](https://www.codechef.com/problems/TEMPBAL)
- **Difficulty Rating**: 1245
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks us to find the minimum number of seconds required to bring all `N` chambers to a temperature of 0. Initially, the `i`-th chamber has temperature `A_i`. We are guaranteed that the sum of all initial temperatures, `A_1 + A_2 + ... + A_N`, is 0.

An operation consists of choosing an integer `k` (where `1 <= k < N`) and transferring 1 unit of heat from chamber `k` to chamber `k+1`, or vice-versa. Each such operation takes 1 second.

## Intuition & Mathematical Observation

Let's define `S_k` as the prefix sum of temperatures: `S_k = A_1 + A_2 + ... + A_k`.
By definition, `S_0 = 0`. The problem statement guarantees `S_N = A_1 + A_2 + ... + A_N = 0`.
Our goal is to reach a state where all `A_i = 0`. This is equivalent to reaching a state where all `S_k = 0` for `k = 1, ..., N`. (Since `A_k = S_k - S_{k-1}`, if all `S_k` are 0, then all `A_k` must also be 0).

Consider the effect of an operation: transferring 1 unit of heat between chamber `k` and chamber `k+1`.
1.  **Transfer 1 unit from chamber `k` to chamber `k+1`**:
    *   `A_k` decreases by 1.
    *   `A_{k+1}` increases by 1.
    *   How does this affect the prefix sums `S_j`?
        *   For `j < k`: `S_j` remains unchanged, as `A_j` for `j <= k` are not affected.
        *   For `j = k`: `S_k = A_1 + ... + A_k`. Since `A_k` decreases by 1, `S_k` also decreases by 1.
        *   For `j > k`: `S_j = A_1 + ... + A_k + A_{k+1} + ... + A_j`. Since `A_k` decreases by 1 and `A_{k+1}` increases by 1, their sum `A_k + A_{k+1}` remains unchanged. Consequently, any prefix sum `S_j` that includes both `A_k` and `A_{k+1}` (i.e., `j > k`) remains unchanged.
    *   Therefore, transferring 1 unit from chamber `k` to `k+1` *decreases* `S_k` by 1 and leaves all other `S_j` (for `j != k`) unchanged.

2.  **Transfer 1 unit from chamber `k+1` to chamber `k`**:
    *   `A_k` increases by 1.
    *   `A_{k+1}` decreases by 1.
    *   Following similar logic, this operation *increases* `S_k` by 1 and leaves all other `S_j` (for `j != k`) unchanged.

The crucial observation is that an operation at boundary `k` (between chamber `k` and `k+1`) *only* affects `S_k`. It does not interfere with `S_j` for any `j != k`. This means that the number of operations required to make `S_k = 0` is independent of the operations required for any other `S_j`.

To make `S_k` equal to 0 from its initial value, we need to perform `|S_k|` operations at boundary `k`.
*   If `S_k > 0`, we need to decrease `S_k` by `S_k` units. This requires `S_k` transfers from chamber `k` to `k+1`.
*   If `S_k < 0`, we need to increase `S_k` by `|S_k|` units. This requires `|S_k|` transfers from chamber `k+1` to `k`.
In both cases, it takes `|S_k|` seconds.

Since operations for different `k` are independent, the total minimum number of seconds required is the sum of `|S_k|` for all `k` from `1` to `N-1`. We don't need to consider `S_N` because it's guaranteed to be 0, and `S_0` is always 0.

Thus, the total minimum seconds = `|S_1| + |S_2| + ... + |S_{N-1}|`.

The algorithm is straightforward:
1. Initialize `current_prefix_sum = 0` and `total_seconds = 0`.
2. Iterate `i` from `0` to `N-1` (representing `A_1` to `A_N`):
   a. Read the temperature `A_{i+1}`.
   b. Add `A_{i+1}` to `current_prefix_sum`. Now `current_prefix_sum` holds `S_{i+1}`.
   c. If `i < N-1` (meaning we are calculating `S_1` through `S_{N-1}`), add `abs(current_prefix_sum)` to `total_seconds`.
3. Print `total_seconds`.

**Example:** `N=3`, `A = [1, -2, 1]`
*   `S_0 = 0`
*   `i=0`: Read `A_1 = 1`. `current_prefix_sum = 1`. `i < N-1` (0 < 2), so `total_seconds += abs(1) = 1`.
*   `i=1`: Read `A_2 = -2`. `current_prefix_sum = 1 + (-2) = -1`. `i < N-1` (1 < 2), so `total_seconds += abs(-1) = 1 + 1 = 2`.
*   `i=2`: Read `A_3 = 1`. `current_prefix_sum = -1 + 1 = 0`. `i` is not less than `N-1` (2 is not < 2), so we don't add `abs(0)`.
Final `total_seconds = 2`.

**Data Type Considerations:**
*   `A_i` can be up to `10^6`. `N` can be up to `5 * 10^5`.
*   `S_k` (prefix sum) can be up to `N * max(|A_i|) = 5 * 10^5 * 10^6 = 5 * 10^{11}`. This requires a `long long` data type.
*   `total_seconds` is the sum of `N-1` such `|S_k|` values. In the worst case, it can be approximately `N * (N * max(|A_i|)) = 5 * 10^5 * 5 * 10^{11} = 2.5 * 10^{17}`. This also requires a `long long` data type.

## Complexity Analysis

*   **Time Complexity**: The solution iterates through the `N` chambers exactly once for each test case. Inside the loop, all operations (reading input, addition, absolute value, comparison) take constant time. Therefore, the time complexity for a single test case is $O(N)$. Given that the sum of `N` over all test cases does not exceed $2 \cdot 10^6$, the total time complexity across all test cases is $O(\sum N)$, which is efficient enough.

*   **Space Complexity**: The solution uses a few variables (`n`, `current_prefix_sum`, `total_seconds`, `a_val`) to store intermediate values. These variables occupy a constant amount of memory, regardless of the input size `N`. We do not store the entire array `A`. Therefore, the space complexity is $O(1)$ per test case.

## Solution Code

```cpp
#include <bits/stdc++.h> // Includes all standard libraries

// Use the standard namespace to avoid prefixing std::
using namespace std;

// Function to solve a single test case
void solve() {
    int n;
    cin >> n; // Read N, the number of chambers

    long long current_prefix_sum = 0; // Stores S_k, the sum of A_1 to A_k
                                      // Needs long long as A_i can be up to 10^6 and N up to 5*10^5,
                                      // so S_k can be up to 5*10^11.
    long long total_seconds = 0;      // Stores the sum of |S_k| for k=1 to N-1
                                      // Needs long long as it can be up to N * (N * max(|A_i|))
                                      // which is approx 5*10^5 * 5*10^11 = 2.5*10^17.

    // Iterate through the chambers to calculate prefix sums
    for (int i = 0; i < n; ++i) {
        long long a_val; // Temperature of the current chamber A_{i+1} (1-indexed) or A_i (0-indexed)
        cin >> a_val;
        
        // Update the current prefix sum
        // If A is 0-indexed: current_prefix_sum after this line is sum(A_0...A_i)
        // If A is 1-indexed: current_prefix_sum after this line is sum(A_1...A_{i+1})
        // For consistency with problem statement (S_k = sum A_1...A_k), let's use 1-indexed thinking for S_k.
        // So, after reading A_i (which is A_{i+1} in 1-indexed terms), current_prefix_sum becomes S_{i+1}.
        current_prefix_sum += a_val;

        // We need to sum |S_k| for k from 1 to N-1.
        // S_0 is always 0. S_N is always 0 (given constraint that sum of A_i is 0).
        // The loop variable `i` goes from 0 to N-1.
        // When `i` is 0, `current_prefix_sum` is S_1.
        // When `i` is N-2, `current_prefix_sum` is S_{N-1}.
        // When `i` is N-1, `current_prefix_sum` is S_N. We should NOT add S_N to total_seconds.
        // So, we add `abs(current_prefix_sum)` only if `i` is less than `n-1`.
        if (i < n - 1) {
            total_seconds += abs(current_prefix_sum);
        }
    }
    
    // Print the minimum number of seconds for this test case
    cout << total_seconds << "\n";
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This is crucial for competitive programming problems with large I/O.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t; // Read the number of test cases
    while (t--) {
        solve(); // Solve each test case
    }

    return 0;
}
```