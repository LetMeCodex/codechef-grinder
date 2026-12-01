# [Little Elephant and Strings (LUCKYSTR)](https://www.codechef.com/problems/LUCKYSTR)
- **Difficulty Rating**: 1166
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks us to classify `N` "found lucky strings" as either "Good" or "Bad" based on two conditions. We are also given `K` "favorite lucky strings".

A found lucky string `B` is considered "Good" if:
1.  Its length is 47 or more.
2.  **OR** (if its length is less than 47), it contains at least one of the `K` favorite lucky strings as a substring.

If neither of these conditions is met, the string `B` is "Bad". We need to output "Good" or "Bad" for each of the `N` found strings.

**Constraints:**
*   `K` (number of favorite strings): 1 to 50
*   `N` (number of found strings): 1 to 50
*   Length of favorite strings: 1 to 50
*   Length of found strings: 1 to 100

## Intuition & Mathematical Observation

The problem statement directly provides the rules for classifying a string as "Good" or "Bad". There are no complex mathematical observations required; the solution involves a direct implementation of these rules.

The core idea is to process each of the `N` found strings `B` sequentially and apply the conditions in the specified order:

1.  **Prioritize the length check**: The first condition (`length >= 47`) is very quick to check (constant time). If a string satisfies this, we immediately know it's "Good" and can move to the next found string without any further processing. This is an optimization, as strings with length 47 or more do not need the potentially more expensive substring check.

2.  **If length is less than 47, then check for substrings**: Only if the first condition fails (i.e., `length < 47`), we proceed to the second condition. We iterate through all `K` favorite strings. For each favorite string, we check if it exists as a substring within the current `B`.
    *   If we find *any* favorite string as a substring, `B` is "Good", and we can stop checking further favorite strings for the current `B`.
    *   If we iterate through all `K` favorite strings and none are found as a substring, then `B` is "Bad".

The constraints on `K`, `N`, and string lengths are relatively small, indicating that a straightforward implementation of these checks will be efficient enough. The maximum length of `B` for which the substring check is performed is 46, which significantly limits the complexity of the `string::find` operation.

## Complexity Analysis

Let:
*   `K` be the number of favorite strings.
*   `N` be the number of found strings to check.
*   `L_fav_max` be the maximum length of a favorite string (up to 50).
*   `L_B_max` be the maximum length of a found string `B` (up to 100).

### Time Complexity: $O(N \cdot K \cdot L_{fav\_max})$

1.  **Reading `K` favorite strings**: This takes $O(K \cdot L_{fav\_max})$ time in total, as we read `K` strings, each up to `L_fav_max` characters long.

2.  **Processing `N` found strings**: For each of the `N` found strings:
    *   **Length check**: `current_B_string.length()` is an $O(1)$ operation.
    *   **Substring check (if length < 47)**: This is the dominant part.
        *   We iterate through all `K` favorite strings in the worst case.
        *   Inside the loop, `current_B_string.find(favorite_strings[j])` is called. The `string::find` method typically has a worst-case time complexity of $O(|text| \cdot |pattern|)$.
        *   Here, `text` is `current_B_string` and `pattern` is `favorite_strings[j]`.
        *   Crucially, this check only occurs if `current_B_string.length() < 47`. So, the maximum length of `current_B_string` for this operation is 46.
        *   The maximum length of `favorite_strings[j]` is `L_fav_max` (50).
        *   Therefore, one `find` operation takes approximately $O(46 \cdot L_{fav\_max})$ time.
        *   Since we might perform this `K` times for a single `B` string (if no substring is found early), the total time for processing one `B` string in the worst case is $O(K \cdot 46 \cdot L_{fav\_max})$.

Combining these, the total time complexity is:
$O(K \cdot L_{fav\_max} \text{ (for reading favorite strings)} + N \cdot (1 \text{ (for length check)} + K \cdot 46 \cdot L_{fav\_max} \text{ (for substring checks)}))$
Since 46 is a constant, this simplifies to:
$O(K \cdot L_{fav\_max} + N \cdot K \cdot L_{fav\_max})$
The dominant term is $O(N \cdot K \cdot L_{fav\_max})$.

Given the maximum constraints: $N=50, K=50, L_{fav\_max}=50$.
The maximum operations would be approximately $50 \cdot 50 \cdot 50 = 125,000$ for the substring checks, plus $50 \cdot 50 = 2,500$ for reading favorite strings. This total of roughly $1.25 \times 10^5$ operations is very efficient and well within typical time limits (usually $10^8$ operations per second).

### Space Complexity: $O(K \cdot L_{fav\_max} + L_{B\_max})$

1.  **`favorite_strings`**: A `std::vector<std::string>` storing `K` strings, each up to `L_fav_max` characters long. This requires $O(K \cdot L_{fav\_max})$ space.
2.  **`current_B_string`**: A `std::string` to store the currently processed found string. This requires $O(L_{B\_max})$ space.

The dominant term is $O(K \cdot L_{fav\_max})$.
Given the maximum constraints: $K=50, L_{fav\_max}=50, L_{B\_max}=100$.
The space required would be approximately $50 \cdot 50 = 2500$ characters for favorite strings and $100$ characters for the current string. This is a very small amount of memory, well within typical memory limits.

## Solution Code

```cpp
#include <bits/stdc++.h> // Includes iostream, vector, string, etc.

// Using namespace std; as requested by the prompt.
using namespace std;

int main() {
    // Fast I/O to speed up input/output operations.
    // Unties cin from cout and disables synchronization with C's stdio.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int K, N;
    cin >> K >> N;

    // Store the K favorite lucky strings.
    // The maximum length of each string is 50, and K is up to 50.
    // Total memory for favorite_strings: 50 * 50 characters = 2500 characters.
    vector<string> favorite_strings(K);
    for (int i = 0; i < K; ++i) {
        cin >> favorite_strings[i];
    }

    // Process each of the N found lucky strings.
    // N is up to 50.
    for (int i = 0; i < N; ++i) {
        string current_B_string;
        cin >> current_B_string;

        bool is_good = false; // Flag to determine if current_B_string is "Good"

        // Condition 1: Check if the length of the string is 47 or more.
        // String length access is O(1).
        if (current_B_string.length() >= 47) {
            is_good = true;
        } else {
            // Condition 2: If length is less than 47, check if any favorite string is a substring.
            // Iterate through all K favorite strings.
            for (int j = 0; j < K; ++j) {
                // string::find returns string::npos if the substring is not found.
                // In the worst case, string::find takes O(|current_B_string| * |favorite_strings[j]|) time.
                // Max |current_B_string| is 46 (since >=47 is handled), max |favorite_strings[j]| is 50.
                // So, one find operation is roughly 46 * 50 = 2300 operations.
                // K such operations: 50 * 2300 = 115,000 operations for one B_i.
                if (current_B_string.find(favorite_strings[j]) != string::npos) {
                    is_good = true;
                    break; // Found a favorite string as a substring, no need to check further for this B_i.
                }
            }
        }

        // Print the result for the current string.
        if (is_good) {
            cout << "Good\n";
        } else {
            cout << "Bad\n";
        }
    }

    return 0;
}
```