# [Swapping Chefs Way (SWAPCW)](https://www.codechef.com/problems/SWAPCW)
- **Difficulty Rating**: 1238
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks whether a given string `S` of length `N` can be transformed into its sorted version by repeatedly applying a specific operation. The allowed operation is to swap the characters at positions `i` and `N+1-i` (1-indexed) for any `1 <= i <= N`. We need to output "YES" if it's possible, and "NO" otherwise.

## Intuition & Mathematical Observation

The core of this problem lies in understanding the effect of the allowed swap operation. The operation `swap(S_i, S_{N+1-i})` means we can swap characters at symmetric positions relative to the center of the string.

Let's consider a pair of characters `(s[i], s[n-1-i])` using 0-indexed notation. The allowed operation means we can either keep them as `(s[i], s[n-1-i])` or swap them to `(s[n-1-i], s[i])`. This implies that for any such symmetric pair of positions `i` and `n-1-i`, the *set* of characters `{s[i], s[n-1-i]}` remains the same, but their *order* can be chosen freely.

To transform the original string `s` into its sorted version, let's call it `sorted_s`, we need to ensure that for every position `j` (from `0` to `n-1`), `s[j]` can eventually become `sorted_s[j]`.

Consider a symmetric pair of positions `(i, n-1-i)` in the target `sorted_s`. The characters at these positions will be `sorted_s[i]` and `sorted_s[n-1-i]`. Since `sorted_s` is sorted in non-decreasing order, we know that `sorted_s[i] <= sorted_s[n-1-i]`.

Now, look at the original string `s`. At positions `i` and `n-1-i`, we have characters `s[i]` and `s[n-1-i]`. Because we can swap these two characters, the *set* of characters available for these two positions is `{s[i], s[n-1-i]}`. For `s` to be transformable into `sorted_s`, it must be possible to arrange the characters `s[i]` and `s[n-1-i]` such that they become `sorted_s[i]` and `sorted_s[n-1-i]` respectively.

This means the *set* of characters `{s[i], s[n-1-i]}` must be identical to the *set* of characters `{sorted_s[i], sorted_s[n-1-i]}`. Since we know `sorted_s[i] <= sorted_s[n-1-i]`, and we can always choose to place the smaller character at index `i` and the larger character at index `n-1-i` (by potentially swapping `s[i]` and `s[n-1-i]`), the condition simplifies to:
1.  `std::min(s[i], s[n-1-i])` must be equal to `sorted_s[i]`.
2.  `std::max(s[i], s[n-1-i])` must be equal to `sorted_s[n-1-i]`.

We need to check this condition for all `i` from `0` up to `n/2 - 1`.

What about the middle character if `N` is odd?
If `N` is odd, there is a single middle character at index `n/2` (0-indexed). According to the 1-indexed problem statement, for `i = (N+1)/2`, the symmetric position is `N+1 - (N+1)/2 = (N+1)/2`. This means the middle character `S_{(N+1)/2}` can only swap with itself, effectively remaining unchanged. Therefore, if `N` is odd, the character `s[n/2]` (0-indexed) *must already be* equal to `sorted_s[n/2]`. If it's not, it's impossible to sort the string.

Combining these observations, the solution strategy is:
1.  Create a sorted copy of the input string, `sorted_s`.
2.  Iterate `i` from `0` to `n/2 - 1`:
    *   Compare the set `{s[i], s[n-1-i]}` with `{sorted_s[i], sorted_s[n-1-i]}`.
    *   Specifically, check if `std::min(s[i], s[n-1-i]) == sorted_s[i]` AND `std::max(s[i], s[n-1-i]) == sorted_s[n-1-i]`.
    *   If this condition fails for any `i`, it's impossible, so output "NO" and terminate.
3.  If `N` is odd:
    *   Check if `s[n/2] == sorted_s[n/2]`.
    *   If this condition fails, output "NO" and terminate.
4.  If all checks pass, it's possible, so output "YES".

## Complexity Analysis

*   **Time Complexity**:
    *   Reading input `N` and string `S`: $O(N)$.
    *   Creating a copy `sorted_s` and sorting it: $O(N \log N)$ due to `std::sort`.
    *   Iterating through the first half of the string (`n/2` iterations) and performing constant time operations (`std::min`, `std::max`, comparisons): $O(N)$.
    *   Checking the middle character (if `N` is odd): $O(1)$.
    The dominant operation is sorting, so the overall time complexity is $\mathcal{O}(N \log N)$.

*   **Space Complexity**:
    *   Storing the input string `S`: $O(N)$.
    *   Storing the sorted string `sorted_s`: $O(N)$.
    The overall space complexity is $\mathcal{O}(N)$ for storing the strings.

## Solution Code

```cpp
#include <iostream> // Required for std::cin, std::cout
#include <string>   // Required for std::string
#include <algorithm> // Required for std::sort, std::min, std::max

// Function to solve a single test case
void solve() {
    int n;
    std::cin >> n; // Read the length of the string
    std::string s;
    std::cin >> s; // Read the string

    // Create a sorted version of the input string
    std::string sorted_s = s;
    std::sort(sorted_s.begin(), sorted_s.end());

    bool possible = true; // Flag to track if sorting is possible

    // Iterate through the first half of the string (0-indexed)
    // For each index `i`, we consider the pair of characters (s[i], s[n-1-i])
    // These are the characters at symmetric positions from the front and back.
    // The problem states that we can swap s[i] and s[n-1-i] (using 1-indexed i, S_i and S_{N+1-i}).
    // This means the set of characters {s[i], s[n-1-i]} can be arranged in any order.
    // To achieve the sorted string, the set of characters {s[i], s[n-1-i]}
    // must be identical to the set of characters {sorted_s[i], sorted_s[n-1-i]}.
    // Since sorted_s is sorted, we know sorted_s[i] <= sorted_s[n-1-i].
    // Therefore, we must have:
    // min(s[i], s[n-1-i]) == sorted_s[i]
    // max(s[i], s[n-1-i]) == sorted_s[n-1-i]
    for (int i = 0; i < n / 2; ++i) {
        char char1 = s[i];
        char char2 = s[n - 1 - i];

        char min_char_original = std::min(char1, char2);
        char max_char_original = std::max(char1, char2);

        char min_char_target = sorted_s[i];
        char max_char_target = sorted_s[n - 1 - i];

        // If the character sets do not match, it's impossible to sort
        if (min_char_original != min_char_target || max_char_original != max_char_target) {
            possible = false;
            break; // No need to check further
        }
    }

    // If N is odd, there is a middle character s[n/2] (0-indexed).
    // This character is symmetric to itself (i.e., S_{(N+1)/2} swaps with S_{(N+1)/2}).
    // Thus, it cannot be moved or changed.
    // Its value must already be equal to the middle character of the sorted string.
    // The loop above only checks pairs, so this middle character needs a separate check.
    if (n % 2 == 1) {
        if (s[n / 2] != sorted_s[n / 2]) {
            possible = false;
        }
    }

    // Print the result based on the 'possible' flag
    if (possible) {
        std::cout << "YES\n";
    } else {
        std::cout << "NO\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // std::ios_base::sync_with_stdio(false) unties C++ streams from C standard streams.
    // std::cin.tie(NULL) prevents std::cout from flushing before std::cin reads input.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t;
    std::cin >> t; // Read the number of test cases
    while (t--) {
        solve(); // Solve each test case
    }

    return 0; // Indicate successful execution
}
```