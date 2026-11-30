# [Chef And His Characters (CHEFCHR)](https://www.codechef.com/problems/CHEFCHR)
- **Difficulty Rating**: 1283
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks us to analyze a given string `S` and determine if it contains any "lovely" substrings. A substring is considered "lovely" if it is exactly 4 characters long and contains the characters 'c', 'h', 'e', 'f' exactly once, in any order.

If no such "lovely" substring exists in `S`, we should output "normal". If one or more "lovely" substrings are found, we should output "lovely X", where `X` is the total count of such substrings.

## Intuition & Mathematical Observation

The core of this problem revolves around finding substrings of a fixed length (4 characters) that are permutations of "chef". This immediately suggests using a **sliding window** technique.

Here's the breakdown of the intuition:

1.  **Fixed Window Size:** We are interested in substrings of exactly 4 characters. This is a classic indicator for a fixed-size sliding window.
2.  **Character Frequencies:** For a 4-character substring to be a permutation of "chef", it must contain 'c', 'h', 'e', 'f' each exactly once. This means we need a way to efficiently count the occurrences of characters within our current 4-character window. A frequency array (e.g., `std::vector<int> freq(26, 0)` for lowercase English letters) is perfect for this.
3.  **Efficient Window Movement:** When the window slides one position to the right:
    *   The character at the leftmost end of the previous window leaves. Its count in the frequency array should be decremented.
    *   A new character at the rightmost end enters the window. Its count in the frequency array should be incremented.
    This allows us to update the character counts for the new window in $O(1)$ time.
4.  **Checking the "Lovely" Condition:** After each window update, we need to check if the current window satisfies the "lovely" condition. This means verifying that `freq['c'] == 1`, `freq['h'] == 1`, `freq['e'] == 1`, and `freq['f'] == 1`. This check involves looking up 4 specific indices in the frequency array, which is an $O(1)$ operation.
5.  **Edge Case:** If the input string `S` has a length less than 4, it's impossible to form any 4-character substring. In this case, the answer must be "normal".

**Algorithm Steps:**

1.  Read the input string `S`.
2.  Get its length, `n`.
3.  Handle the edge case: If `n < 4`, print "normal" and terminate for this test case.
4.  Initialize `lovely_count = 0`.
5.  Initialize a frequency array `freq` of size 26 (for 'a' through 'z') with all counts set to 0.
6.  **Initialize the first window:** Iterate through the first 4 characters of `S` (from index 0 to 3) and populate `freq` with their counts.
7.  Check if this initial window `S[0...3]` is "lovely" using our `check_chef` function. If it is, increment `lovely_count`.
8.  **Slide the window:** Iterate from `i = 1` up to `n - 4`. In each iteration, `i` represents the starting index of the current 4-character window `S[i...i+3]`.
    *   Decrement the frequency of the character `S[i-1]` (the character leaving the window).
    *   Increment the frequency of the character `S[i+3]` (the new character entering the window).
    *   Check if the current window `S[i...i+3]` is "lovely". If it is, increment `lovely_count`.
9.  After the loop finishes, if `lovely_count > 0`, print "lovely " followed by `lovely_count`. Otherwise, print "normal".

## Complexity Analysis

*   **Time Complexity**:
    *   Reading the input string `S` takes $O(N)$ time, where $N$ is the length of `S`.
    *   Initializing the frequency array for the first window (4 characters) takes $O(1)$ time.
    *   The sliding window loop runs `N - 4` times. Inside the loop, we perform constant-time operations: two array updates (decrement and increment) and a constant-time check (`check_chef` function, which looks at 4 fixed indices). Thus, each iteration is $O(1)$.
    *   The total time for the sliding window part is $(N-4) \times O(1) = O(N)$.
    *   Overall, for a single test case, the time complexity is dominated by reading the string and sliding the window, resulting in $O(N)$.
    *   Given `T` test cases, the total time complexity is $O(T \cdot N)$. With $T \le 100$ and $N \le 10^5$, this is approximately $100 \times 10^5 = 10^7$ operations, which is efficient enough for the given time limits.

*   **Space Complexity**:
    *   Storing the input string `S` requires $O(N)$ space.
    *   The frequency array `freq` is of fixed size 26 (for 'a' through 'z'). This requires $O(1)$ auxiliary space, as its size does not depend on the input string length `N`.
    *   Therefore, the total space complexity is $O(N)$ due to the input string, or $O(1)$ if considering only auxiliary space.

## Solution Code

```cpp
#include <iostream> // Required for std::cin, std::cout
#include <string>   // Required for std::string
#include <vector>   // Required for std::vector

// Function to check if a window contains 'c', 'h', 'e', 'f' exactly once.
// It takes a constant reference to the frequency vector to avoid copying
// and ensure it's not modified within the function.
bool check_chef(const std::vector<int>& freq) {
    // The characters 'c', 'h', 'e', 'f' must each appear exactly once.
    // Their counts in the frequency array must be 1.
    return freq['c' - 'a'] == 1 &&
           freq['h' - 'a'] == 1 &&
           freq['e' - 'a'] == 1 &&
           freq['f' - 'a'] == 1;
}

// Function to solve a single test case
void solve() {
    std::string s;
    std::cin >> s; // Read the input string

    int n = s.length(); // Get the length of the string

    // If the string is shorter than 4 characters, it's impossible to form "chef"
    // from a contiguous 4-character substring.
    if (n < 4) {
        std::cout << "normal\n";
        return;
    }

    int lovely_count = 0; // Counter for the number of "lovely" substrings found
    std::vector<int> freq(26, 0); // Frequency array for lowercase English letters ('a' through 'z')

    // Initialize the frequency counts for the first window (s[0] to s[3])
    for (int i = 0; i < 4; ++i) {
        freq[s[i] - 'a']++; // Increment count for the character
    }

    // Check if the first window is a "lovely" substring
    if (check_chef(freq)) {
        lovely_count++;
    }

    // Slide the window through the rest of the string
    // The loop iterates from the second window (starting at index 1) up to the last possible window.
    // The last window starts at index n-4 (s[n-4] to s[n-1]).
    for (int i = 1; i <= n - 4; ++i) {
        // Character s[i-1] is leaving the window, so decrement its count
        freq[s[i-1] - 'a']--;
        // Character s[i+3] is entering the window, so increment its count
        freq[s[i+3] - 'a']++;

        // Check if the current window (s[i] to s[i+3]) is a "lovely" substring
        if (check_chef(freq)) {
            lovely_count++;
        }
    }

    // Output the result based on the total count of "lovely" substrings
    if (lovely_count > 0) {
        std::cout << "lovely " << lovely_count << "\n";
    } else {
        std::cout << "normal\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // std::ios_base::sync_with_stdio(false) unties C++ streams from C standard streams.
    // std::cin.tie(NULL) prevents std::cout from flushing before each std::cin operation.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t; // Variable to store the number of test cases
    std::cin >> t; // Read the number of test cases
    while (t--) { // Loop through each test case
        solve(); // Call the solve function for the current test case
    }

    return 0; // Indicate successful execution
}
```