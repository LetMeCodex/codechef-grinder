# [Playing with OR (FIZZBUZZ2304)](https://www.codechef.com/problems/FIZZBUZZ2304)
- **Difficulty Rating**: 1365
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks us to consider an array `A` of `N` integers and an integer `K`. We need to find all contiguous subarrays (windows) of length `K`. For each such subarray, we must calculate the bitwise OR of all its elements. Our goal is to count how many of these subarrays have an odd bitwise OR sum.

## Intuition & Mathematical Observation

The core of this problem lies in understanding the properties of the bitwise OR operation, specifically how it relates to odd and even numbers.

A number is odd if its least significant bit (LSB) is 1. A number is even if its LSB is 0.

Consider the bitwise OR of a set of numbers:
1.  **If all numbers in the set are even**: Each number has a 0 at its LSB. When you perform a bitwise OR on numbers that all have a 0 at a specific bit position, the result will also have a 0 at that bit position. Therefore, if all numbers are even, their bitwise OR will be even.
    *   Example: `2 (010) OR 4 (100) = 6 (110)` (even)
2.  **If at least one number in the set is odd**: This means at least one number has a 1 at its LSB. When you perform a bitwise OR, if any of the operands has a 1 at a particular bit position, the result will have a 1 at that position. Thus, if even one number in the set is odd, the LSB of the bitwise OR result will be 1, making the overall result odd.
    *   Example: `2 (010) OR 3 (011) = 3 (011)` (odd)
    *   Example: `4 (100) OR 5 (101) = 5 (101)` (odd)
    *   Example: `1 (001) OR 3 (011) OR 5 (101) = 7 (111)` (odd)

From this observation, the problem simplifies significantly: **A subarray of length `K` will have an odd bitwise OR sum if and only if it contains at least one odd number.**

With this simplification, the problem transforms into counting the number of subarrays of length `K` that contain at least one odd number. This can be efficiently solved using a **sliding window** technique.

We maintain a count of odd numbers within the current window of size `K`.
1.  **Initialization**: Calculate the `odd_count` for the first window `[0, K-1]`. If `odd_count > 0`, increment our total answer.
2.  **Sliding**: As the window slides one position to the right:
    *   The element `A[i-K]` leaves the window. If `A[i-K]` was odd, decrement `odd_count`.
    *   The element `A[i]` enters the window. If `A[i]` is odd, increment `odd_count`.
    *   After updating `odd_count` for the new window, if `odd_count > 0`, increment our total answer.

This process continues until the window reaches the end of the array.

## Complexity Analysis

*   **Time Complexity**: $O(N)$
    *   Reading the input array `A` takes $O(N)$ time.
    *   Initializing the `odd_count` for the first window of size `K` takes $O(K)$ time.
    *   The sliding window loop iterates `N - K` times. In each iteration, we perform constant time operations (checking parity, incrementing/decrementing `odd_count`). This takes $O(N-K)$ time.
    *   Therefore, the total time complexity for a single test case is $O(N + K + (N-K)) = O(N)$.
    *   Given `T` test cases, the overall time complexity is $O(T \cdot N)$.

*   **Space Complexity**: $O(N)$
    *   We store the input array `A` which requires $O(N)$ space.
    *   A few integer variables (`n`, `k`, `odd_count`, `ans`, loop counters) require $O(1)$ additional space.
    *   Thus, the total space complexity is $O(N)$.

## Solution Code

```cpp
#include <bits/stdc++.h> // Includes iostream, vector, etc.

using namespace std; // As requested by the problem statement

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int odd_count = 0;
    int ans = 0; // int is sufficient for ans, max N is 5e5

    // Initialize the first window (elements from index 0 to k-1)
    for (int i = 0; i < k; ++i) {
        if (a[i] % 2 != 0) { // Check if odd (A_i % 2 != 0)
            odd_count++;
        }
    }

    // If the first window contains at least one odd number, count it
    if (odd_count > 0) {
        ans++;
    }

    // Slide the window
    // The window moves from [0, k-1] to [1, k], then [2, k+1], ..., up to [n-k, n-1]
    // The loop variable 'i' represents the rightmost element of the current window.
    // So, 'i' goes from k to n-1.
    // When 'i' is k, the window is [1, k]. Element a[0] leaves, a[k] enters.
    // When 'i' is n-1, the window is [n-k, n-1]. Element a[n-k-1] leaves, a[n-1] enters.
    for (int i = k; i < n; ++i) {
        // Element leaving the window is a[i-k]
        if (a[i - k] % 2 != 0) {
            odd_count--;
        }
        // Element entering the window is a[i]
        if (a[i] % 2 != 0) {
            odd_count++;
        }

        // Check the current window (which now ends at index i)
        if (odd_count > 0) {
            ans++;
        }
    }

    cout << ans << "\n";
}

int main() {
    // Fast I/O setup
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t; // Read the number of test cases
    while (t--) { // Loop through each test case
        solve();
    }

    return 0;
}
```