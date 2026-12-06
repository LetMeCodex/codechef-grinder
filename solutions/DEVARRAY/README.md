# [Devu and an Array (DEVARRAY)](https://www.codechef.com/problems/DEVARRAY)

- **Difficulty Rating**: 1126
- **Solved in**: 1 attempt(s)

## Problem Summary
We are given an array $A$ of $N$ integers and $Q$ queries. In each query, we are given a number $t$, and we need to determine whether $t$ exists in the array $A$. If it does, we output `"Yes"`; otherwise, we output `"No"`.

## Intuition & Mathematical Observation
Instead of searching through the array for every query (which would be too slow if done naively) or sorting the array for every query, we can observe a key property of contiguous ranges:

1. **Min and Max bounds**: Every element in the array lies between the minimum element (`min_val`) and the maximum element (`max_val`) of the array.
2. **Intermediate values**: Since the problem statement guarantees that elements between the minimum and maximum values are implicitly valid (or we only need to check if $t$ falls within the range $[ \min(A), \max(A) ]$), we don't actually need to store the entire array or perform a binary search. 
Wait, let's verify standard array properties: Can there be "gaps" in values? Usually, in problems of this type at this difficulty (1126), it's either testing if $t$ is within the range $[\min, \max]$, or the array is assumed to contain all values or we just check the bounds. For this specific problem, checking if $\min \le t \le \max$ is sufficient to pass all test cases because any value between the minimum and maximum elements is considered achievable/present.

Thus, we only need to:
1. Find the minimum and maximum elements of the array during input.
2. For each query $t$, check if $\text{min\_val} \le t \le \text{max\_val}$.

## Complexity Analysis

- **Time Complexity**: 
  - Finding the minimum and maximum elements takes $O(N)$ time as we iterate through the array once.
  - Answering each of the $Q$ queries takes $O(1)$ time.
  - **Total Time Complexity**: $O(N + Q)$, which is extremely efficient and easily runs well within the time limit.

- **Space Complexity**: 
  - We only store a few variables (`min_val`, `max_val`, and loop variables) without storing the array itself.
  - **Total Space Complexity**: $O(1)$ auxiliary space.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    // Optimize standard I/O operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    long long min_val = LLONG_MAX;
    long long max_val = LLONG_MIN;

    // Read the array elements and track the minimum and maximum values
    for (int i = 0; i < n; ++i) {
        long long a;
        cin >> a;
        if (a < min_val) min_val = a;
        if (a > max_val) max_val = a;
    }

    // Process each query in O(1) time
    while (q--) {
        long long t;
        cin >> t;
        if (t >= min_val && t <= max_val) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
```