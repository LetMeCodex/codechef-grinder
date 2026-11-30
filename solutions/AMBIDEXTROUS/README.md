# [I Can Use Both Hands! (AMBIDEXTROUS)](https://www.codechef.com/problems/AMBIDEXTROUS)
- **Difficulty Rating**: 948
- **Solved in**: 1 attempt(s)

## Problem Summary

Chef is ambidextrous, meaning he can write with his left hand and code with his right hand simultaneously. He has a writing speed of `L` pages per minute and a coding speed of `R` lines per minute. He works for a total of `M` minutes. His total satisfaction is calculated as the sum of the number of pages he *started* and the number of lines he *finished*. We need to calculate Chef's total satisfaction for given `L`, `R`, and `M`.

## Intuition & Mathematical Observation

The core of this problem lies in correctly interpreting "pages started" and "lines finished" in the context of integer arithmetic.

1.  **Pages Started**: If Chef writes `L` pages per minute and works for `M` minutes, the number of pages he *starts* is equivalent to `ceil(M / L)`. This is because even if he only works for a fraction of the time required to complete a page, that page is still considered "started".
    *   For example, if `L=10` (10 pages/min) and `M=1` (1 minute), he starts 1 page.
    *   If `L=10` and `M=10`, he starts 1 page.
    *   If `L=10` and `M=11`, he starts 2 pages (the first one is finished, the second one is started).
    *   In integer arithmetic, `ceil(A / B)` can be computed as `(A + B - 1) / B`.
    *   So, `pages_started = (M + L - 1) / L`.

2.  **Lines Finished**: If Chef codes `R` lines per minute and works for `M` minutes, the number of lines he *finishes* is equivalent to `floor(M / R)`. This means only fully completed lines count towards his satisfaction.
    *   For example, if `R=10` (10 lines/min) and `M=1` (1 minute), he finishes 0 lines.
    *   If `R=10` and `M=10`, he finishes 1 line.
    *   If `R=10` and `M=19`, he finishes 1 line.
    *   In integer arithmetic, `floor(A / B)` is simply `A / B`.
    *   So, `lines_finished = M / R`.

3.  **Total Satisfaction**: The problem states that total satisfaction is the sum of pages started and lines finished.
    *   `total_satisfaction = pages_started + lines_finished`.

The solution directly applies these two integer division techniques to calculate the satisfaction.

## Complexity Analysis

-   **Time Complexity**: $O(T)$
    The program reads `T` test cases. For each test case, it performs a constant number of arithmetic operations (addition, subtraction, division) and input/output operations. These operations take constant time, $O(1)$. Therefore, the total time complexity is directly proportional to the number of test cases, $O(T)$.

-   **Space Complexity**: $O(1)$
    The program uses a fixed number of integer variables (`T`, `L`, `R`, `M`, `pages_started`, `lines_finished`, `total_satisfaction`) to store input and intermediate results. The memory usage does not depend on the input values or the number of test cases (beyond storing `T` itself). Hence, the space complexity is constant, $O(1)$.

## Solution Code

```cpp
#include <bits/stdc++.h> // Includes all standard libraries, as per problem instructions

// Using namespace std; is common in competitive programming and allowed by instructions
using namespace std; 

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This is a common practice in competitive programming to avoid TLE (Time Limit Exceeded).
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    cin >> T; // Read the number of test cases

    while (T--) { // Loop T times, decrementing T in each iteration
        int L, R, M;
        cin >> L >> R >> M; // Read Chef's writing speed (L), coding speed (R), and total minutes (M)

        // Calculate the number of pages Chef has started.
        // The problem states that "started" pages count.
        // This is equivalent to ceil(M / L).
        // In integer arithmetic, ceil(A / B) can be computed as (A + B - 1) / B.
        int pages_started = (M + L - 1) / L;

        // Calculate the number of lines of code Chef has finished.
        // The problem states that "finished" lines count.
        // This is equivalent to floor(M / R).
        // In integer arithmetic, floor(A / B) is simply A / B.
        int lines_finished = M / R;

        // Chef's total satisfaction is the sum of pages started and lines finished.
        int total_satisfaction = pages_started + lines_finished;

        // Output the result for the current test case, followed by a newline.
        cout << total_satisfaction << "\n";
    }

    return 0; // Indicate successful execution
}
```