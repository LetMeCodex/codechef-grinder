# [Three Dices (THREDICE)](https://www.codechef.com/problems/THREDICE)
- **Difficulty Rating**: 1175
- **Solved in**: 2 attempt(s)

## Problem Summary

The problem asks us to calculate the probability that a third person, rolling a standard six-sided die, obtains a score strictly greater than the sum of the scores of two other people. The scores of the first two people, `X` and `Y`, are given. We need to output this probability as a floating-point number, formatted to exactly 6 decimal places.

## Intuition & Mathematical Observation

1.  **Identify the Goal**: We need to find the probability that the third person's roll, let's call it `Z`, satisfies `Z > (X + Y)`.

2.  **Possible Outcomes for `Z`**: A standard six-sided die can result in any integer from 1 to 6, inclusive. Each outcome (1, 2, 3, 4, 5, 6) has an equal probability of `1/6`. The total number of possible outcomes for `Z` is 6.

3.  **Favorable Outcomes for `Z`**: We need to count how many of these possible values for `Z` (i.e., from 1 to 6) are strictly greater than `X + Y`. Let `S = X + Y`. We are looking for `Z` such that `S < Z <= 6`.

4.  **Counting Favorable Outcomes**:
    *   The smallest possible value for `Z` that satisfies `Z > S` is `S + 1`.
    *   The largest possible value for `Z` is 6.
    *   So, we are looking for integers `Z` in the range `[S + 1, 6]`.
    *   The number of integers in a range `[A, B]` (inclusive) is `B - A + 1`.
    *   Applying this, the count of favorable outcomes would be `6 - (S + 1) + 1 = 6 - S`.

5.  **Handling Edge Cases**:
    *   What if `S` is large, such that `S + 1` is already greater than 6? For example, if `S = 6` (e.g., `X=3, Y=3`), then `S + 1 = 7`. There are no `Z` in `[1, 6]` that are greater than 6. In this case, the count of favorable outcomes should be 0.
    *   The formula `6 - S` would give `6 - 6 = 0` for `S=6`, which is correct.
    *   What if `S = 7` (e.g., `X=3, Y=4`)? Then `S + 1 = 8`. The formula `6 - S` would give `6 - 7 = -1`, which is incorrect as a count.
    *   To correctly handle all cases, we should take the maximum of 0 and the calculated count. So, the number of winning outcomes is `max(0, 6 - S)`. This ensures that if `S` is 6 or more, the count becomes 0.

6.  **Calculating Probability**:
    *   Probability = (Number of favorable outcomes) / (Total number of outcomes)
    *   Probability = `max(0, 6 - (X + Y)) / 6.0`

7.  **Output Format**: The problem requires the output to be formatted to 6 decimal places. In C++, `printf("%.6f\n", probability);` is the standard way to achieve this.

## Complexity Analysis

*   **Time Complexity**: $O(1)$ per test case.
    *   For each test case, the operations involve reading two integers, performing a few arithmetic calculations (addition, subtraction, `std::max`), and printing a double. All these operations take constant time.
    *   Since there are `T` test cases, the total time complexity will be $O(T)$.
*   **Space Complexity**: $O(1)$
    *   The solution uses a fixed number of variables (`X`, `Y`, `sum_of_first_two`, `winning_outcomes_count`, `probability`, `T`) regardless of the input values. This constant amount of memory usage leads to $O(1)$ space complexity.

## Solution Code

```cpp
#include <iostream>  // For std::cin
#include <cstdio>    // For printf
#include <algorithm> // For std::max

// It's good practice to qualify names with std:: or use 'using namespace std;'
// For competitive programming, 'using namespace std;' is common.
// However, for minimal includes and to avoid potential name clashes,
// we'll explicitly use std:: for cin and max, and printf for output.

void solve() {
    int X, Y;
    std::cin >> X >> Y; // Read X and Y

    int sum_of_first_two = X + Y;

    // Calculate the number of winning outcomes for the third person.
    // The third person wins if their roll Z is strictly greater than sum_of_first_two.
    // Possible rolls for Z are 1, 2, 3, 4, 5, 6.
    // We need to count Z in [1, 6] such that Z > sum_of_first_two.
    // This is equivalent to counting integers Z in the range [sum_of_first_two + 1, 6].
    // The number of such integers is 6 - (sum_of_first_two + 1) + 1, which simplifies to 6 - sum_of_first_two.
    // If this count is negative (i.e., sum_of_first_two is 6 or more), it means no Z in [1, 6] can satisfy the condition.
    // So, we take the maximum of 0 and (6 - sum_of_first_two).
    int winning_outcomes_count = std::max(0, 6 - sum_of_first_two);

    // The total number of possible outcomes for the third die is 6.
    // Each outcome has a probability of 1/6.
    double probability = static_cast<double>(winning_outcomes_count) / 6.0;

    // Output the probability with required precision using printf.
    // "%.6f" formats a double to 6 decimal places. "\n" adds a newline.
    printf("%.6f\n", probability);
}

int main() {
    // Fast I/O for std::cin. This unties cin from cout and disables synchronization with C stdio.
    // Note: This only affects std::cin and std::cout, not printf.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T; // Read the number of test cases
    while (T--) {
        solve(); // Solve each test case
    }

    return 0;
}
```