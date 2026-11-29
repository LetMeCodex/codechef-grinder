# [Distinct Codes (DISTCODE)](https://www.codechef.com/problems/DISTCODE)
- **Difficulty Rating**: 1234
- **Solved in**: 2 attempt(s)

## Problem Summary

The problem asks us to count the number of distinct 2-letter contiguous substrings (codes) present in a given string `S`. The string `S` consists of uppercase English letters. We need to process multiple test cases.

For example, if `S = "ABABA"`, the 2-letter codes are:
- "AB" (from `S[0]S[1]`)
- "BA" (from `S[1]S[2]`)
- "AB" (from `S[2]S[3]`)
- "BA" (from `S[3]S[4]`)

The distinct codes are "AB" and "BA". So, the answer would be 2.

## Intuition & Mathematical Observation

The core requirement is to find *distinct* 2-letter codes. A `std::set` is an ideal data structure for this, as it automatically stores only unique elements.

1.  **Iterate and Extract**: We can iterate through the input string `S` from the first character up to the second-to-last character. For each index `i`, the characters `S[i]` and `S[i+1]` form a 2-letter code.

2.  **Storing Distinct Codes**:
    *   **Using `std::set<std::string>`**: A straightforward approach would be to create `std::string` objects for each 2-letter code (e.g., `S.substr(i, 2)`) and insert them into a `std::set<std::string>`. While correct, creating `std::string` objects involves dynamic memory allocation and string comparisons, which can be relatively slow.
    *   **Using `std::set<int>` (Optimization)**: Since there are only 26 possible uppercase English letters, there are a total of $26 \times 26 = 676$ possible distinct 2-letter codes. This is a very small, fixed number. We can map each 2-letter code `XY` to a unique integer.
        *   Let 'A' correspond to 0, 'B' to 1, ..., 'Z' to 25.
        *   A code `XY` can be uniquely represented by the integer `(X - 'A') * 26 + (Y - 'A')`.
        *   For example:
            *   "AA" -> `(0 * 26) + 0 = 0`
            *   "AZ" -> `(0 * 26) + 25 = 25`
            *   "BA" -> `(1 * 26) + 0 = 26`
            *   "ZZ" -> `(25 * 26) + 25 = 650 + 25 = 675`
        *   This mapping generates integers in the range `[0, 675]`.
        *   Using `std::set<int>` is highly efficient because integer comparisons are extremely fast, and `int` objects are small and fixed-size. This avoids the overhead associated with `std::string` objects.

3.  **Count**: After iterating through the entire string and inserting all generated integer codes into the set, the final size of the set will be the total number of distinct 2-letter codes.

## Complexity Analysis

*   **Time Complexity**:
    *   **Input Reading**: Reading the string `S` takes $O(|S|)$ time.
    *   **Iteration**: The loop runs `|S| - 1` times, which is $O(|S|)$.
    *   **Inside the loop**:
        *   Extracting characters `S[i]` and `S[i+1]` takes $O(1)$ time.
        *   Encoding the 2-letter code into an integer takes $O(1)$ time.
        *   Inserting an integer into `std::set<int>`: A `std::set` stores elements in a balanced binary search tree. Insertion takes $O(\log N)$ time, where `N` is the number of elements currently in the set. In this problem, the maximum possible number of distinct 2-letter codes is $26 \times 26 = 676$. Therefore, `N` is at most 676. `log 676` is a very small constant (approximately 9.4 in base 2). So, each insertion effectively takes $O(1)$ time in the context of the overall string length.
    *   **Total for one test case**: $O(|S|) + O(|S|) \times O(1) = O(|S|)$.
    *   **For `T` test cases**: The total time complexity is $O(T \times |S|)$.
    *   Given constraints: `T` up to 100, `|S|` up to $10^5$. Maximum operations: $100 \times 10^5 = 10^7$, which is well within typical time limits (usually $10^8$ operations per second).

*   **Space Complexity**:
    *   **Input String**: Storing the input string `S` requires $O(|S|)$ space.
    *   **`distinct_codes_int` set**: The set stores at most $26 \times 26 = 676$ integers. Each integer takes a constant amount of space. Therefore, the space used by the set is $O(1)$ (or more precisely, $O(26^2)$ which is a constant).
    *   **Total Space**: The dominant factor is the input string, so the total space complexity is $O(|S|)$.

## Solution Code

```cpp
#include <iostream> // For std::cin, std::cout
#include <string>   // For std::string
#include <set>      // For std::set

// Using namespace std; is common in competitive programming to reduce verbosity.
using namespace std;

void solve() {
    string s; // Declare a string variable to store the input string.
    cin >> s; // Read the input string S.

    // Use a set of integers to store unique 2-letter codes.
    // Each 2-letter code "XY" can be uniquely represented as an integer:
    // (X - 'A') * 26 + (Y - 'A').
    // This avoids the overhead of std::string objects (memory allocation, copying)
    // and string comparisons, making insertions much faster.
    set<int> distinct_codes_int;

    // Iterate through the string to extract all possible 2-letter contiguous substrings.
    // The loop runs from index 0 up to s.length() - 2.
    // This ensures that s[i] and s[i+1] are always valid characters.
    for (int i = 0; i < s.length() - 1; ++i) {
        // Get the two characters forming the country code.
        char char1 = s[i];
        char char2 = s[i+1];

        // Encode the two characters into a single integer.
        // 'A' corresponds to 0, 'B' to 1, ..., 'Z' to 25.
        // The first character contributes (char1 - 'A') * 26 to its value,
        // and the second character contributes (char2 - 'A').
        // This creates a unique integer for each possible 2-letter combination.
        int code = (char1 - 'A') * 26 + (char2 - 'A');
        
        // Insert the integer code into the set.
        // std::set automatically handles uniqueness and keeps elements sorted.
        distinct_codes_int.insert(code);
    }

    // The size of the set gives the total number of distinct 2-letter codes found.
    cout << distinct_codes_int.size() << "\n"; // Print the result followed by a newline.
}

int main() {
    // Optimize C++ standard streams for faster input/output operations.
    // ios_base::sync_with_stdio(false) unties C++ streams from C standard streams.
    // cin.tie(NULL) prevents cin from flushing cout before each input operation.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t; // Variable to store the number of test cases.
    cin >> t; // Read the number of test cases.
    while (t--) { // Loop through each test case.
        solve(); // Call the solve function for the current test case.
    }

    return 0; // Indicate successful program execution.
}
```