# Odd String (LMP2)

- **Difficulty Rating**: 1074
- **Solved in**: 1 attempt(s)

## Problem Summary

Given a string $S$ of length $N$, we need to determine if it's possible to assign each character a unique position from $1$ to $N$ such that for any two occurrences of the same character, the difference between their assigned positions is odd.

## Intuition & Mathematical Observation

The core of the problem lies in the condition that the difference between the positions of any two occurrences of the same character must be odd. Let's consider a character, say 'a', that appears multiple times in the string.

Suppose 'a' appears at positions $p_1, p_2, p_3, \dots, p_k$, where $p_1 < p_2 < p_3 < \dots < p_k$. The problem states that for any $i \neq j$, $|p_i - p_j|$ must be odd.

Let's analyze the implications of this condition:

1.  **If a character appears only once:** There are no pairs of occurrences, so the condition is vacuously true. Any character appearing once can be assigned a position without violating any rules related to itself.

2.  **If a character appears exactly twice:** Let the positions be $p_1$ and $p_2$, with $p_1 < p_2$. The condition requires $|p_2 - p_1|$ to be odd. This means $p_2 - p_1$ must be odd. This is achievable if $p_1$ and $p_2$ have different parities (one is even, the other is odd). For example, we can assign them to indices 0 and 1 (0-indexed) or 1 and 2 (1-indexed).

3.  **If a character appears three or more times:** Let the positions be $p_1, p_2, p_3$ with $p_1 < p_2 < p_3$.
    The conditions are:
    *   $p_2 - p_1$ must be odd.
    *   $p_3 - p_2$ must be odd.
    *   $p_3 - p_1$ must be odd.

    Now, consider the sum of the first two differences:
    $(p_2 - p_1) + (p_3 - p_2) = p_3 - p_1$.

    If $(p_2 - p_1)$ is odd and $(p_3 - p_2)$ is odd, then their sum, $(p_3 - p_1)$, must be even (odd + odd = even).
    This directly contradicts the requirement that $(p_3 - p_1)$ must also be odd.

    Therefore, if any character appears three or more times, it's impossible to satisfy the condition.

**Conclusion:** The problem boils down to checking the frequency of each character in the input string. If any character appears more than twice, the answer is "NO". Otherwise, if all characters appear at most twice, the answer is "YES". This is because if all characters appear at most twice, we can always find distinct positions with different parities for the two occurrences of any character.

## Complexity Analysis

-   **Time Complexity**: $O(N)$, where $N$ is the length of the string.
    We iterate through the string once to count the frequency of each character. The map operations (insertion and lookup) take on average $O(1)$ time for characters. Then, we iterate through the map, which at most contains 26 entries (for lowercase English alphabets). This part is constant time.

-   **Space Complexity**: $O(1)$ (or $O(\Sigma)$ where $\Sigma$ is the size of the alphabet).
    We use a map to store the counts of characters. Since the alphabet is fixed (e.g., 26 lowercase English letters), the maximum size of the map is constant, regardless of the input string length $N$.

## Solution Code

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

int main() {
    // Optimize C++ standard streams for competitive programming
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t; // Number of test cases
    std::cin >> t;
    while (t--) {
        int n; // Length of the string
        std::cin >> n;
        std::string s; // The input string
        std::cin >> s;

        // Use a map to store the frequency of each character.
        // The key is the character, and the value is its count.
        std::map<char, int> counts;
        for (char c : s) {
            counts[c]++;
        }

        bool possible = true; // Assume it's possible initially
        // Iterate through the character counts in the map.
        for (auto const& [key, val] : counts) {
            // If any character appears more than twice, it's impossible.
            // As explained in the intuition, if a character appears 3 or more times,
            // say at positions p1 < p2 < p3, then (p2-p1) is odd and (p3-p2) is odd
            // implies (p3-p1) is even, which violates the condition.
            if (val > 2) {
                possible = false; // Mark as impossible
                break;            // No need to check further
            }
        }

        // Output the result based on whether it's possible or not.
        if (possible) {
            std::cout << "YES\n";
        } else {
            std::cout << "NO\n";
        }
    }
    return 0;
}
```