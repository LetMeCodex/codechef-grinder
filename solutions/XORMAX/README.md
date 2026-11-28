# [Maximise XOR (XORMAX)](https://www.codechef.com/problems/XORMAX)
- **Difficulty Rating**: 1229
- **Solved in**: 3 attempt(s)

## Problem Summary

The problem asks us to take two binary strings, `A` and `B`, of equal length `N`. We are allowed to rearrange the characters (bits) of string `A` independently to form a new string `A'`, and similarly rearrange the characters of string `B` independently to form `B'`. Our goal is to choose these rearrangements `A'` and `B'` such that the bitwise XOR sum `A' XOR B'` is maximized. We need to output this maximum possible XOR sum as a binary string.

## Intuition & Mathematical Observation

To maximize the value of a binary string, we want to have as many '1's as possible, especially at the most significant (leftmost) positions. The XOR operation works as follows:
- `0 XOR 0 = 0`
- `0 XOR 1 = 1`
- `1 XOR 0 = 1`
- `1 XOR 1 = 0`

Notice that a '1' in the XOR result `A' XOR B'` occurs only when the corresponding bits in `A'` and `B'` are different (i.e., one is '0' and the other is '1'). To maximize the XOR sum, we should aim to maximize the total number of positions where `A'[i]` and `B'[i]` are different.

Let's count the number of '1's and '0's in the original strings `A` and `B`. Since we can rearrange the characters independently, the counts of '1's and '0's in `A'` will be the same as in `A`, and similarly for `B'` and `B`.

Let:
- `count_a_1`: number of '1's in string `A`
- `count_a_0`: number of '0's in string `A` (`N - count_a_1`)
- `count_b_1`: number of '1's in string `B`
- `count_b_0`: number of '0's in string `B` (`N - count_b_1`)

To get a '1' in the XOR result, we need to pair a '1' from one string with a '0' from the other. There are two ways to achieve this:
1.  Pair a '1' from `A'` with a '0' from `B'`. The maximum number of such pairs we can form is limited by the available '1's in `A` and '0's in `B`. This is `min(count_a_1, count_b_0)`.
2.  Pair a '0' from `A'` with a '1' from `B'`. Similarly, the maximum number of such pairs is `min(count_a_0, count_b_1)`.

These two types of pairings use different types of bits (e.g., a '1' from `A` vs. a '0' from `A`), so they are independent. The total maximum number of '1's we can achieve in the XOR result is the sum of these two quantities:

`max_ones = min(count_a_1, count_b_0) + min(count_a_0, count_b_1)`

Once we determine `max_ones`, we know that the resulting binary string `A' XOR B'` will have `max_ones` number of '1's and `N - max_ones` number of '0's. To maximize the *value* of this binary string, we should place all the '1's at the most significant (leftmost) positions. Therefore, the final answer will be a binary string consisting of `max_ones` '1's followed by `N - max_ones` '0's.

**Example:**
Let `A = "101"`, `B = "010"`, `N = 3`.
- `count_a_1 = 2`, `count_a_0 = 1`
- `count_b_1 = 1`, `count_b_0 = 2`

1.  Pairs of (1 from `A'`, 0 from `B'`): `min(count_a_1, count_b_0) = min(2, 2) = 2`
2.  Pairs of (0 from `A'`, 1 from `B'`): `min(count_a_0, count_b_1) = min(1, 1) = 1`

Total `max_ones = 2 + 1 = 3`.
The resulting string will have three '1's and `3 - 3 = 0` '0's.
Output: `"111"`

We can achieve this by rearranging `A` to `A' = "110"` and `B` to `B' = "001"`.
Then `A' XOR B' = "110" XOR "001" = "111"`.

## Complexity Analysis

Let `N` be the length of the input strings and `T` be the number of test cases.

-   **Time Complexity**:
    For each test case:
    1.  Reading strings `A` and `B`: $O(N)$
    2.  Counting '1's in `A`: $O(N)$
    3.  Counting '1's in `B`: $O(N)$
    4.  Calculating `count_a_0`, `count_b_0`, and `max_ones`: $O(1)$
    5.  Constructing the result string by appending characters: $O(N)$
    6.  Printing the result string: $O(N)$
    Thus, for a single test case, the time complexity is $O(N)$.
    Given that the sum of `N` over all test cases is limited (typically $2 \cdot 10^5$), the total time complexity across all test cases is $O(\sum N)$.

-   **Space Complexity**:
    For each test case:
    1.  Storing input strings `A` and `B`: $O(N)$
    2.  Storing the `result` string: $O(N)$
    Other variables (like counts, `T`, `n`) use $O(1)$ space.
    Therefore, the space complexity for a single test case is $O(N)$.

## Solution Code

```cpp
#include <iostream>
#include <string>
#include <algorithm> // For std::min
#include <vector>    // Not strictly needed for this solution, but often useful

int main() {
    // Optimize C++ standard streams for faster input/output.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T; // Read the number of test cases
    while (T--) {
        std::string A, B;
        std::cin >> A >> B; // Read the two binary strings

        int n = A.length(); // Get the length of the strings

        // Count '1's in string A
        int count_a_1 = 0;
        for (char c : A) {
            if (c == '1') {
                count_a_1++;
            }
        }

        // Count '1's in string B
        int count_b_1 = 0;
        for (char c : B) {
            if (c == '1') {
                count_b_1++;
            }
        }

        // Calculate '0's in string A and B
        int count_a_0 = n - count_a_1;
        int count_b_0 = n - count_b_1;

        // To maximize the XOR sum, we want to maximize the number of positions
        // where the bits are different. This happens when we pair a '1' from one
        // string with a '0' from the other.
        //
        // We can pair min(count_a_1, count_b_0) '1's from A with '0's from B.
        // We can pair min(count_a_0, count_b_1) '0's from A with '1's from B.
        //
        // The total number of '1's in the XOR result will be the sum of these two.
        int max_ones = std::min(count_a_1, count_b_0) + std::min(count_a_0, count_b_1);

        // The result is a binary string of length N.
        // The maximum XOR value will have 'max_ones' number of '1's
        // and (n - max_ones) number of '0's.
        // To represent the maximum XOR value, we construct a binary string
        // with 'max_ones' '1's followed by (n - max_ones) '0's.
        // This is because in binary representation, '1's at higher positions
        // contribute more to the value.
        std::string result = "";
        for (int i = 0; i < max_ones; ++i) {
            result += '1';
        }
        for (int i = 0; i < n - max_ones; ++i) {
            result += '0';
        }
        std::cout << result << std::endl; // Print the resulting binary string
    }
    return 0;
}

```