# [Test Match Target (TESTTGT)](https://www.codechef.com/problems/TESTTGT)
- **Difficulty Rating**: 286
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem describes a cricket test match scenario. Australia bats first, scoring `X` runs. Then India bats, scoring `Y` runs. Australia bats again in their second innings, scoring `Z` runs. India is about to bat in their second innings (which is the 4th innings of the match). We need to determine the minimum number of runs India must score in their upcoming innings to win the match. A team wins by strictly exceeding the opponent's total score.

## Intuition & Mathematical Observation

Let's break down the scores and the winning condition:

1.  **Australia's Total Score**: Australia bats in the 1st and 3rd innings. Their combined total score is `X + Z`. Let's call this `australia_total`.
2.  **India's Current Score**: India has completed their first innings (the 2nd innings of the match), scoring `Y` runs. Let's call this `india_current`.
3.  **India's Winning Condition**: India wins if their total score (after their second innings) is *strictly greater* than `australia_total`.
    Let `R` be the runs India scores in their second innings (the 4th innings).
    India wins if `india_current + R > australia_total`.

Now, we need to find the *minimum* integer `R` that satisfies this condition.

*   **Case 1: India has already won.**
    It's possible that `india_current` (India's score after their first innings) is *already* strictly greater than `australia_total`. In this scenario, India has already won the match before even batting in the 4th innings. Therefore, they need `0` additional runs to win.

*   **Case 2: India has not yet won.**
    This means `india_current <= australia_total`. To win, India needs to score enough runs to first match `australia_total`, and then one additional run to strictly exceed it.
    *   Runs needed to reach `australia_total`: `australia_total - india_current`.
    *   Runs needed to *strictly exceed* `australia_total`: `(australia_total - india_current) + 1`.

Combining these two cases, we can formulate the logic:

```
australia_total = X + Z
india_current = Y

if india_current > australia_total:
    runs_needed = 0
else:
    runs_needed = (australia_total - india_current) + 1
```

This logic covers all scenarios and correctly calculates the minimum runs India needs to win.

## Complexity Analysis

*   **Time Complexity**: $O(1)$
    The program performs a fixed number of arithmetic operations (two additions, one subtraction) and one comparison. It also involves constant-time input/output operations. The number of operations does not depend on the magnitude of the input scores, only on the fixed structure of the problem. Therefore, the time complexity is constant.

*   **Space Complexity**: $O(1)$
    The program uses a fixed number of integer variables (`X`, `Y`, `Z`, `australia_total_score`, `india_current_score`, `runs_needed_in_4th_innings`) to store input and intermediate results. The memory usage does not scale with the input values. Therefore, the space complexity is constant.

## Solution Code

```cpp
#include <bits/stdc++.h> // Includes iostream and other standard libraries

// Using the standard namespace as requested
using namespace std;

int main() {
    // Enable fast I/O operations as requested.
    // This unties cin from cout and disables synchronization with C's stdio.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Declare variables to store the input scores.
    // X: Australia's score in the 1st innings.
    // Y: India's score in the 2nd innings.
    // Z: Australia's score in the 3rd innings.
    int X, Y, Z;

    // Read the three space-separated integers from standard input.
    cin >> X >> Y >> Z;

    // Calculate Australia's combined total score from their two innings.
    // Australia bats in the 1st (X runs) and 3rd (Z runs) innings.
    int australia_total_score = X + Z;

    // India's current total score after their first innings (2nd innings of the match).
    // India has batted once (Y runs) and is yet to bat in the 4th innings.
    int india_current_score = Y;

    // Variable to store the minimum number of runs India must score in the 4th innings to win.
    int runs_needed_in_4th_innings;

    // According to the problem statement, India wins by strictly exceeding the opponent's total.
    // There's a special condition: if India's current score already exceeds Australia's combined total,
    // India has already won before the 4th innings.
    if (india_current_score > australia_total_score) {
        // If India has already won, they need 0 more runs in the 4th innings.
        runs_needed_in_4th_innings = 0;
    } else {
        // If India has not yet won (i.e., india_current_score <= australia_total_score),
        // they need to score enough runs to first match Australia's total,
        // and then one additional run to strictly exceed it.
        //
        // Runs required to reach Australia's total = australia_total_score - india_current_score.
        // To strictly exceed, India needs 1 more run than that.
        // So, total runs needed = (australia_total_score - india_current_score) + 1.
        runs_needed_in_4th_innings = (australia_total_score - india_current_score) + 1;
    }

    // Print the calculated minimum number of runs India must score,
    // followed by a newline character as required for output format.
    cout << runs_needed_in_4th_innings << "\n";

    // Return 0 to indicate successful program execution.
    return 0;
}
```