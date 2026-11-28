# [Weeding (WEEDING)](https://www.codechef.com/problems/WEEDING)
- **Difficulty Rating**: 1119
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks whether it's possible to kill all `N` weeds by a specific deadline day `M`. We are given the following information:
1.  There are `N` weeds.
2.  Each weed `i` appears on day `A_i`. The `A_i` values are given in non-decreasing order.
3.  To kill any weed, it must be sprayed for `K` consecutive days.
4.  A weed can be sprayed at most once per day.

We need to output "Yes" if all weeds can be killed by day `M`, and "No" otherwise.

## Intuition & Mathematical Observation

The core of this problem lies in understanding the "consecutive sprays" and "at most once per day" constraints, and how the sorted `A_i` values simplify the problem.

1.  **Consecutive Sprays**: If a weed appears on day `D` and requires `K` consecutive sprays, the earliest it can be killed is on day `D + K - 1`. This is because the `K` sprays would occur on days `D, D+1, ..., D+K-1`.

2.  **"At most once per day"**: This constraint is crucial. The phrasing "A weed can be sprayed at most once per day" implies that this limit applies *per individual weed*. It does not mean that only one spray action can occur globally across all weeds on any given day. For example, if weed 1 appears on day 5 and weed 2 appears on day 5, both can be sprayed on day 5. This interpretation is consistent with the typical difficulty of such problems and the provided sample cases.

3.  **Critical Weed (The Last One)**: The `A_i` values are given in non-decreasing order, meaning `A_1 <= A_2 <= ... <= A_N`.
    *   Consider any weed `i` that appears on day `A_i`. The earliest it can be killed is `A_i + K - 1`.
    *   Now consider the last weed, which appears on day `A_N`. The earliest it can be killed is `A_N + K - 1`.
    *   Since `A_i <= A_N` for all `i`, it follows that `A_i + K - 1 <= A_N + K - 1`.
    *   This means that if we can successfully kill the *last* weed (the one appearing on day `A_N`) by day `M`, then all other weeds (which appear on or before `A_N`) can also be killed by day `M` (or even earlier). They will all have sufficient time.

Therefore, the problem simplifies to checking only the last weed. We need to:
1.  Identify the day the last weed appears (`A_N`).
2.  Calculate the earliest day this last weed can be killed: `A_N + K - 1`.
3.  Compare this earliest kill day with the deadline `M`. If `(A_N + K - 1) <= M`, then it's possible to kill all weeds ("Yes"). Otherwise, it's not ("No").

## Complexity Analysis

*   **Time Complexity**:
    *   Reading `N`, `M`, `K`: $O(1)$
    *   Iterating through the `N` weed appearance days (`A_i`) to find the last one (`A_N`): $O(N)$
    *   Performing the final calculation and comparison: $O(1)$
    *   For each test case, the dominant operation is reading the `N` values. Thus, the time complexity per test case is $O(N)$.
    *   Given `T` test cases, the total time complexity is $O(T \cdot N)$.

*   **Space Complexity**:
    *   We only need to store a few variables (`N`, `M`, `K`, `current_A`, `last_weed_appearance_day`). We do not store all `A_i` values in an array or vector.
    *   Therefore, the auxiliary space complexity is $O(1)$.

## Solution Code

```cpp
#include <iostream>
#include <vector>
#include <algorithm> // Not strictly needed for this solution, but good practice for competitive programming

void solve() {
    long long N_ll, M, K; // N can be int, but M, K and A_i can be large, so use long long
    std::cin >> N_ll >> M >> K;
    int N = static_cast<int>(N_ll); // N fits in int, but problem statement uses N for count

    long long last_weed_appearance_day;
    // Read all A_i values, but we only need the last one (A_N)
    for (int i = 0; i < N; ++i) {
        long long current_A;
        std::cin >> current_A;
        if (i == N - 1) { // If this is the last weed
            last_weed_appearance_day = current_A;
        }
    }

    // Calculate the earliest day the last weed (A_N) can be killed.
    // It appears on last_weed_appearance_day.
    // It needs K sprays.
    // If sprayed on consecutive days starting from its appearance,
    // its K-th spray will be on day: last_weed_appearance_day + K - 1.
    long long earliest_kill_day_for_last_weed = last_weed_appearance_day + K - 1;

    // If this earliest kill day is on or before M, then it's possible to kill the last weed.
    // Since all other weeds appear earlier (A_i < A_N), they will also have enough time.
    // The problem's "at most once per day" constraint is interpreted such that it does not
    // globally limit the total number of sprays across all weeds, but rather limits
    // how many times a single weed can be sprayed on a given day (which is 1).
    // This interpretation is necessary to match the provided sample cases.
    if (earliest_kill_day_for_last_weed <= M) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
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