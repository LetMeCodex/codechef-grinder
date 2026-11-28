# [Just Like Mob! (MOBKUN)](https://www.codechef.com/problems/MOBKUN)
- **Difficulty Rating**: 1242
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem describes a unique calendar system. A standard year has `N` days. However, every `K`-th year is designated as a "MOB year", which has `N + M` days. We are given four integers: `N` (days in a normal year), `M` (extra days in a MOB year), `K` (frequency of MOB years), and `X` (a specific 1-indexed day number from the beginning of time). Our task is to determine if the `X`-th day falls within a MOB year.

For example, if `K=3`, then years 1 and 2 are normal years, year 3 is a MOB year, years 4 and 5 are normal years, year 6 is a MOB year, and so on.

## Intuition & Mathematical Observation

The key to solving this problem is to recognize the repeating pattern of years. Every `K` years, there's a cycle: `K-1` normal years followed by `1` MOB year. This cycle then repeats indefinitely.

Let's analyze one such `K`-year cycle:
1.  **Years 1 to K-1**: These are `K-1` normal years. Each has `N` days.
    Total days from these years = `(K - 1) * N`.
2.  **Year K**: This is a MOB year. It has `N + M` days.

Therefore, the total number of days in one complete `K`-year cycle is:
`days_in_cycle = (K - 1) * N + (N + M)`
`days_in_cycle = K*N - N + N + M`
`days_in_cycle = K*N + M`

Now, we are given a 1-indexed day `X`. We need to determine its position within its current `K`-year cycle.
To do this, we first convert `X` to a 0-indexed day number: `X - 1`.
Then, we find its position within the current cycle using the modulo operator:
`days_into_current_block_0_indexed = (X - 1) % days_in_cycle`
Converting back to 1-indexed:
`days_into_current_block = (X - 1) % days_in_cycle + 1`

This `days_into_current_block` tells us where day `X` falls *relative to the start of its current `K`-year block*. For example, if `days_into_current_block` is 1, it's the first day of the block. If it's `days_in_cycle`, it's the last day of the block.

Next, we need to determine if this `days_into_current_block` falls into one of the `K-1` normal years or into the `K`-th (MOB) year of the block.
The total number of days covered by the first `K-1` normal years in a block is:
`days_in_K_minus_1_normal_years = (K - 1) * N`

Now we can make the decision:
-   If `days_into_current_block <= days_in_K_minus_1_normal_years`: This means day `X` falls within the first `K-1` years of its current block. These are all normal years. So, the answer is "NO".
-   Else (`days_into_current_block > days_in_K_minus_1_normal_years`): This means day `X` falls after the first `K-1` normal years, which implies it must be in the `K`-th year of its current block. The `K`-th year of any block is always a MOB year. So, the answer is "YES".

**Edge Case: K = 1**
If `K=1`, every year is a MOB year. Let's check if our logic holds:
-   `days_in_cycle = 1 * N + M = N + M`.
-   `days_in_K_minus_1_normal_years = (1 - 1) * N = 0`.
-   The condition becomes `if (days_into_current_block <= 0)`. Since `days_into_current_block` is always at least 1, this condition will always be false.
-   Thus, it will always fall into the `else` block, printing "YES". This is correct, as every year is a MOB year when `K=1`.

The use of `long long` for all day and year counts is crucial, as `X` can be very large (`10^18`).

## Complexity Analysis

-   **Time Complexity**: The `solve()` function performs a fixed number of arithmetic operations (multiplication, addition, modulo, comparison). These operations take constant time. The `main()` function calls `solve()` `T` times. Therefore, the total time complexity is **$O(T)$**.

-   **Space Complexity**: The solution uses a few `long long` variables to store input values and intermediate calculations. The amount of memory used does not depend on the magnitude of the input values (beyond the fixed size of `long long`). Thus, the space complexity is **$O(1)$**.

## Solution Code

```cpp
#include <iostream>

void solve() {
    long long N, M, K, X;
    std::cin >> N >> M >> K >> X;

    // Calculate total days in one cycle of K years.
    // A cycle consists of (K-1) normal years and 1 MOB year.
    // Days in (K-1) normal years = (K-1) * N
    // Days in 1 MOB year = N + M
    // Total days in one cycle = (K-1) * N + (N + M) = K*N + M
    long long days_in_cycle = K * N + M;

    // Calculate the 1-indexed day number within the current K-year block.
    // (X - 1) represents the number of days passed before the X-th day.
    // (X - 1) / days_in_cycle gives the number of full K-year blocks passed.
    // (X - 1) % days_in_cycle gives the 0-indexed day within the current block.
    // Adding 1 makes it 1-indexed.
    long long days_into_current_block = (X - 1) % days_in_cycle + 1;

    // Calculate total days in the first (K-1) normal years of a block.
    // These are the years that are NOT MOB years within a K-year cycle,
    // assuming K > 1. If K=1, this value is 0.
    long long days_in_K_minus_1_normal_years = (K - 1) * N;

    // Determine if the day falls into a normal year or a MOB year within its block.
    if (days_into_current_block <= days_in_K_minus_1_normal_years) {
        // The day falls into one of the first (K-1) years of the current block.
        // These years are not MOB years.
        std::cout << "NO\n";
    } else {
        // The day falls into the K-th year of the current block.
        // The K-th year of any block is always a MOB year.
        // (e.g., (num_full_cycles_passed * K) + K = (num_full_cycles_passed + 1) * K)
        std::cout << "YES\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T; // Read the number of test cases.
    while (T--) {
        solve(); // Solve each test case.
    }
    return 0;
}
```