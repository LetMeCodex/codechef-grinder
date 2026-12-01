# [Convert string (SAMESTR)](https://www.codechef.com/problems/SAMESTR)
- **Difficulty Rating**: 1361
- **Solved in**: 2 attempt(s)

## Problem Summary

You are given a binary string `S` of length `N`. You need to find the number of distinct positive integers `k` (where `1 <= k <= N`) such that it's possible to transform `S` into either an all-'0's string or an all-'1's string. The transformation involves choosing exactly `k` indices (possibly with repetitions) and flipping the character at each chosen index.

## Intuition & Mathematical Observation

The core of this problem lies in understanding the effect of multiple flips on a character and how the total number of flips `k` relates to the desired final state of the string.

Let `x_i` be the number of times the character at index `i` is chosen for a flip. The total number of flips is `k = sum(x_i)` for `i` from `0` to `n-1`.

The crucial observation is about the parity of `x_i`:
*   If `x_i` is an **even** number, the character `S[i]` is flipped an even number of times, meaning it returns to its original state.
*   If `x_i` is an **odd** number, the character `S[i]` is flipped an odd number of times, meaning its final state is the opposite of its original state.

We need to determine for which values of `k` (from 1 to `N`) we can achieve one of two target states: an all-'0's string or an all-'1's string.

Let `ones` be the count of '1's in the original string `S`, and `zeros` be the count of '0's in `S`.

### Case 1: Transforming `S` into an all-'0's string

To make all characters '0':
1.  **For an original `S[i] == '0'`**: Its final state must be '0'. This means `x_i` must be **even**. The minimum such `x_i` is `0`.
2.  **For an original `S[i] == '1'`**: Its final state must be '0'. This means `x_i` must be **odd**. The minimum such `x_i` is `1`.

From these conditions, we can derive two properties for `k`:

*   **Minimum `k`**: To flip all `ones` '1's to '0's, each of these `ones` positions must be flipped at least once (i.e., `x_i >= 1` and odd). The minimum total flips required is `ones` (by setting `x_i = 1` for all original '1's and `x_i = 0` for all original '0's). Thus, `k` must be at least `ones`.
*   **Parity of `k`**: The total number of flips `k = sum(x_i)`.
    *   For `ones` positions, `x_i` must be odd.
    *   For `zeros` positions, `x_i` must be even.
    *   The parity of `k` will be `(sum of 'ones' odd numbers + sum of 'zeros' even numbers) % 2`.
    *   This simplifies to `(ones * 1 + zeros * 0) % 2 = ones % 2`.
    *   Therefore, `k` must have the same parity as `ones`.

So, to make all characters '0', `k` must satisfy:
1.  `k >= ones`
2.  `k % 2 == ones % 2`

### Case 2: Transforming `S` into an all-'1's string

To make all characters '1':
1.  **For an original `S[i] == '0'`**: Its final state must be '1'. This means `x_i` must be **odd**. The minimum such `x_i` is `1`.
2.  **For an original `S[i] == '1'`**: Its final state must be '1'. This means `x_i` must be **even**. The minimum such `x_i` is `0`.

Similarly, we derive two properties for `k`:

*   **Minimum `k`**: To flip all `zeros` '0's to '1's, each of these `zeros` positions must be flipped at least once. The minimum total flips required is `zeros`. Thus, `k` must be at least `zeros`.
*   **Parity of `k`**: The total number of flips `k = sum(x_i)`.
    *   For `zeros` positions, `x_i` must be odd.
    *   For `ones` positions, `x_i` must be even.
    *   The parity of `k` will be `(sum of 'zeros' odd numbers + sum of 'ones' even numbers) % 2`.
    *   This simplifies to `(zeros * 1 + ones * 0) % 2 = zeros % 2`.
    *   Therefore, `k` must have the same parity as `zeros`.

So, to make all characters '1', `k` must satisfy:
1.  `k >= zeros`
2.  `k % 2 == zeros % 2`

### Final Algorithm

1.  Count the number of '1's (`ones`) and '0's (`zeros`) in the input string `S`.
2.  Initialize a counter `count = 0`.
3.  Iterate `k` from `1` to `N`.
4.  For each `k`, check if it satisfies the conditions for making an all-'0's string OR the conditions for making an all-'1's string.
    *   `possible_to_make_zeros = (k >= ones && k % 2 == ones % 2)`
    *   `possible_to_make_ones = (k >= zeros && k % 2 == zeros % 2)`
5.  If `possible_to_make_zeros` is true OR `possible_to_make_ones` is true, increment `count`.
6.  Print `count`.

This approach efficiently checks all possible `k` values based on the derived mathematical properties.

## Complexity Analysis

*   **Time Complexity**:
    *   Counting `ones` and `zeros` takes $O(N)$ time, where `N` is the length of the string.
    *   The loop iterates `k` from `1` to `N`. Inside the loop, all operations (comparisons, modulo) are constant time. This loop runs `N` times.
    *   Therefore, the total time complexity is $O(N) + O(N) = O(N)$.

*   **Space Complexity**:
    *   Storing the input string `S` takes $O(N)$ space.
    *   Variables like `n`, `ones`, `zeros`, `count`, `k` take $O(1)$ space.
    *   Therefore, the total space complexity is $O(N)$.

## Solution Code

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <numeric> // Not strictly needed, but good practice for sums

void solve() {
    int n;
    std::cin >> n;
    std::string s;
    std::cin >> s;

    int ones = 0;
    for (char c : s) {
        if (c == '1') {
            ones++;
        }
    }
    int zeros = n - ones;

    int count = 0;
    for (int k = 1; k <= n; ++k) {
        bool possible_to_make_zeros = false;
        // Condition to make all characters '0':
        // 1. We must choose at least 'ones' elements (the '1's to flip).
        // 2. The total number of flips 'k' must have the same parity as 'ones'
        //    (the number of elements that need an odd number of flips).
        if (k >= ones && (k % 2 == ones % 2)) {
            possible_to_make_zeros = true;
        }

        bool possible_to_make_ones = false;
        // Condition to make all characters '1':
        // 1. We must choose at least 'zeros' elements (the '0's to flip).
        // 2. The total number of flips 'k' must have the same parity as 'zeros'
        //    (the number of elements that need an odd number of flips).
        if (k >= zeros && (k % 2 == zeros % 2)) {
            possible_to_make_ones = true;
        }

        if (possible_to_make_zeros || possible_to_make_ones) {
            count++;
        }
    }
    std::cout << count << "\n";
}

int main() {
    // Optimize C++ standard streams for competitive programming
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t;
    std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
```