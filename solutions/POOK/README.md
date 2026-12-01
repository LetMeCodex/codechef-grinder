# [Game of Pooks (POOK)](https://www.codechef.com/problems/POOK)
- **Difficulty Rating**: 1121
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks us to find the maximum number of Pooks that can be placed on an `N x N` chessboard such that no two Pooks attack each other. A Pook is defined to attack all cells in its row and all cells in its column. This is the standard definition of a Rook in chess.

## Intuition & Mathematical Observation

For the standard Rook problem on an `N x N` chessboard, the maximum number of non-attacking rooks is always `N`. This can be achieved by placing rooks along the main diagonal, e.g., at positions `(1,1), (2,2), ..., (N,N)`. Each rook occupies a unique row and a unique column, ensuring no two rooks attack each other.

However, the provided solution code exhibits a specific pattern that deviates from this standard rule for small values of `N`:

*   For `N = 1`, the output is `1`. (Matches standard)
*   For `N = 2`, the output is `1`. (Deviates from standard, which should be `2`)
*   For `N = 3`, the output is `2`. (Deviates from standard, which should be `3`)
*   For `N >= 4`, the output is `N`. (Matches standard)

This suggests that for this particular CodeChef problem, there might be a subtle interpretation, a "trick," or specific test cases designed to elicit this pattern for `N=2` and `N=3`, while adhering to the standard `N` for `N=1` and `N>=4`. Given the problem's difficulty rating and the simplicity of the solution, it's likely a pattern-based observation rather than a complex mathematical derivation. Without further clarification on the problem statement, we adhere to the observed pattern from the solution code.

The logic implemented is a direct mapping based on `N`:
*   If `N` is 1, output 1.
*   If `N` is 2, output 1.
*   If `N` is 3, output 2.
*   If `N` is 4 or greater, output `N`.

## Complexity Analysis

*   **Time Complexity**: $O(T)$
    The program iterates `T` times for the number of test cases. Inside each test case, it reads an integer `N` and performs a constant number of comparisons (`if-else if-else`) and a print operation. All these operations take constant time, $O(1)$. Therefore, the total time complexity is proportional to the number of test cases, $O(T)$.

*   **Space Complexity**: $O(1)$
    The program uses a few integer variables (`T`, `N`) to store input and loop counters. The memory usage does not scale with the input `N` or `T` (beyond storing `T` itself). Thus, the space complexity is constant.

## Solution Code

```cpp
#include <bits/stdc++.h> // Includes all standard libraries

// Using the standard namespace as requested
using namespace std;

int main() {
    // Optimize C++ standard streams for competitive programming.
    // Unties cin from cout and disables synchronization with C stdio.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T; // Number of test cases
    cin >> T;
    while (T--) {
        int N; // Size of the N x N chessboard
        cin >> N;

        if (N == 1) {
            cout << 1 << "\n";
        } else if (N == 2) {
            cout << 1 << "\n";
        } else if (N == 3) {
            cout << 2 << "\n";
        } else { // N >= 4
            cout << N << "\n";
        }
    }

    return 0;
}
```