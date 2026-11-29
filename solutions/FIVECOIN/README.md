# [Exact Change (FIVECOIN)](https://www.codechef.com/problems/FIVECOIN)
- **Difficulty Rating**: 322
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks us to find the minimum number of coins required to pay exactly `N` rupees. We are given a specific set of coins:
1.  One 5-rupee coin.
2.  An unlimited supply of 1-rupee coins.

We need to determine the fewest coins to make up the total amount `N`.

## Intuition & Mathematical Observation

The core of this problem lies in deciding whether to use the single 5-rupee coin or not. We have two main scenarios based on the value of `N`.

**Case 1: `N < 5`**
If the target amount `N` is less than 5 (e.g., `N=1, 2, 3, 4`), we cannot use the 5-rupee coin. Using it would result in an amount greater than `N`, and the problem implies we need to pay *exactly* `N` rupees.
Therefore, in this case, we must pay `N` rupees using only 1-rupee coins. This will require exactly `N` coins.
*Example: If `N=3`, we use three 1-rupee coins. Total coins: 3.*

**Case 2: `N >= 5`**
If the target amount `N` is 5 or greater, we have a choice, and we want to minimize the number of coins.

*   **Option A: Do NOT use the 5-rupee coin.**
    If we choose not to use the 5-rupee coin, we must pay the entire amount `N` using only 1-rupee coins. This would require `N` coins.

*   **Option B: Use the 5-rupee coin.**
    If we choose to use the 5-rupee coin, we use 1 coin. The remaining amount we need to pay is `N - 5` rupees. We pay this remaining amount using `N - 5` one-rupee coins.
    The total number of coins used in this option would be:
    `1` (for the 5-rupee coin) + `(N - 5)` (for 1-rupee coins) = `N - 4` coins.

Now, let's compare Option A (`N` coins) and Option B (`N - 4` coins).
Since `N` is 5 or greater, `N - 4` will always be less than `N`.
*Example: If `N=5`*
    *   Option A: 5 coins.
    *   Option B: 5 - 4 = 1 coin. (1 is less than 5)
*Example: If `N=10`*
    *   Option A: 10 coins.
    *   Option B: 10 - 4 = 6 coins. (6 is less than 10)

It's clear that when `N >= 5`, using the 5-rupee coin (Option B) always results in fewer coins. Thus, the minimum number of coins is `N - 4`.

**Conclusion:**
*   If `N < 5`, the answer is `N`.
*   If `N >= 5`, the answer is `N - 4`.

This logic covers all possible values of `N` within the problem constraints.

## Complexity Analysis

-   **Time Complexity**: $O(1)$
    The program performs a fixed number of operations regardless of the input value `N`. It reads one integer, performs a single comparison (`if-else`), and prints one integer. There are no loops or recursive calls that depend on `N`. Hence, the execution time is constant.

-   **Space Complexity**: $O(1)$
    The program uses a constant amount of memory. It declares a single integer variable `N` to store the input. The memory usage does not grow with the input value `N`.

## Solution Code

```cpp
#include <bits/stdc++.h> // Includes all standard libraries, common in competitive programming

// Using the standard namespace to avoid prefixing std:: (e.g., std::cin, std::cout)
using namespace std;

int main() {
    // Optimize C++ standard streams for faster input/output.
    // ios_base::sync_with_stdio(false) unties C++ streams from C standard streams,
    // which can speed up I/O operations.
    // cin.tie(NULL) prevents cin from flushing cout before each input operation,
    // further optimizing I/O.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Declare an integer variable 'N' to store the amount to be paid.
    // The problem constraints state 1 <= N <= 20, so 'int' is sufficient.
    int N;
    // Read the value of N from standard input.
    cin >> N;

    // We need to find the minimum number of coins to pay N rupees.
    // We have one 5-rupee coin and an unlimited supply of 1-rupee coins.
    // The 5-rupee coin can be used at most once.

    // Case 1: If N is less than 5.
    // In this scenario, we cannot use the 5-rupee coin because it would exceed
    // the amount N, and the problem implies exact change.
    // Therefore, we must pay N rupees using only 1-rupee coins.
    // This requires exactly N coins.
    if (N < 5) {
        cout << N << "\n";
    }
    // Case 2: If N is 5 or greater.
    // Here, we have two options to consider for minimizing coins:
    // Option A: Do not use the 5-rupee coin.
    //   We pay N rupees using N 1-rupee coins. Total coins: N.
    // Option B: Use the 5-rupee coin.
    //   We use the one 5-rupee coin (1 coin).
    //   The remaining amount to pay is (N - 5) rupees.
    //   We pay this remaining amount using (N - 5) 1-rupee coins.
    //   Total coins: 1 (for the 5-rupee coin) + (N - 5) (for 1-rupee coins) = N - 4.
    // To find the minimum, we compare the results of Option A (N coins)
    // and Option B (N - 4 coins).
    // Since N - 4 is always less than N (for any N), Option B is always
    // the better choice when N is 5 or greater.
    // So, the minimum number of coins is N - 4.
    else { // N >= 5
        cout << N - 4 << "\n";
    }

    // Return 0 to indicate successful program execution.
    return 0;
}
```