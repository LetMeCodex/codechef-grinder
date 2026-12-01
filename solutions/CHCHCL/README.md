# [Chef and Chocolate (CHCHCL)](https://www.codechef.com/problems/CHCHCL)
- **Difficulty Rating**: 1343
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem describes a game played with a chocolate bar of dimensions $N \times M$. Two players take turns making cuts. A cut must divide an existing piece of chocolate along a grid line into two smaller pieces. The game ends when all pieces are $1 \times 1$. The player who makes the last cut wins. We need to determine if the first player wins or loses.

## Intuition & Mathematical Observation

This problem can be solved by recognizing it as a simple impartial game where the total number of moves is fixed.

1.  **Initial State**: We start with one piece of chocolate (the $N \times M$ bar).
2.  **Effect of a Cut**: Each time a player makes a cut, they divide one existing piece into two. This means that every cut increases the total number of chocolate pieces by exactly one.
3.  **End State**: The game ends when all pieces are $1 \times 1$. An $N \times M$ chocolate bar, when fully divided into $1 \times 1$ pieces, will result in exactly $N \times M$ individual pieces.
4.  **Total Number of Cuts**: To go from 1 initial piece to $N \times M$ final pieces, a total of $(N \times M - 1)$ cuts must be made. This number is fixed regardless of how the cuts are made (e.g., cutting horizontally first or vertically first, or in any order).

Since the total number of moves (cuts) is fixed at $(N \times M - 1)$, this is a finite game where the last player to move wins. The winner is determined by the parity of the total number of moves:

*   If the total number of moves $(N \times M - 1)$ is **odd**, the first player makes the 1st, 3rd, 5th, ..., and ultimately the last (odd-numbered) move. Thus, the first player wins.
*   If the total number of moves $(N \times M - 1)$ is **even**, the first player makes the 1st, 3rd, ..., and the second player makes the 2nd, 4th, ..., and ultimately the last (even-numbered) move. Thus, the second player wins.

Now, let's analyze the parity of $(N \times M - 1)$:

*   $(N \times M - 1)$ is odd $\iff N \times M$ is even.
*   $(N \times M - 1)$ is even $\iff N \times M$ is odd.

We need to determine when $N \times M$ is even or odd:

*   $N \times M$ is **even** if at least one of $N$ or $M$ is even. (e.g., $2 \times 3 = 6$, $4 \times 5 = 20$, $2 \times 4 = 8$).
*   $N \times M$ is **odd** if and only if both $N$ and $M$ are odd. (e.g., $3 \times 5 = 15$, $1 \times 7 = 7$).

Combining these observations:

*   The first player wins if $(N \times M - 1)$ is odd, which means $N \times M$ is even. This occurs if $N$ is even OR $M$ is even.
*   The second player wins if $(N \times M - 1)$ is even, which means $N \times M$ is odd. This occurs if both $N$ and $M$ are odd.

Therefore, the condition for the first player to win is `(N % 2 == 0 || M % 2 == 0)`. Otherwise, the second player wins.

## Complexity Analysis

*   **Time Complexity**: $O(T)$
    The program processes $T$ test cases. For each test case, it reads two `long long` integers and performs a constant number of arithmetic operations (modulo and comparison). These operations take constant time, $O(1)$. Therefore, the total time complexity is directly proportional to the number of test cases, $O(T)$.

*   **Space Complexity**: $O(1)$
    The program uses a few variables (`T`, `n`, `m`) to store input and loop counters. The memory usage for these variables is constant and does not depend on the input values of $N$ or $M$. Hence, the space complexity is $O(1)$.

## Solution Code

```cpp
#include <iostream> // Required for standard input/output operations (cin, cout)

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This unties cin/cout from C's stdio and prevents flushing cout before cin.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T; // Declare an integer variable T for the number of test cases.
    std::cin >> T; // Read the number of test cases.

    // Loop T times, once for each test case.
    while (T--) {
        long long n, m; // Declare long long variables for n and m to handle large inputs (up to 10^9).
        std::cin >> n >> m; // Read the dimensions of the chocolate bar.

        // The game is a finite impartial game where the total number of moves is fixed.
        // Each cut increases the number of pieces by one.
        // To go from 1 initial piece to n*m individual 1x1 pieces,
        // exactly (n*m - 1) cuts must be made.
        //
        // If the total number of moves (n*m - 1) is odd, the first player wins.
        // If the total number of moves (n*m - 1) is even, the second player wins.
        //
        // (n*m - 1) is odd  <=> n*m is even.
        // (n*m - 1) is even <=> n*m is odd.
        //
        // n*m is even if at least one of n or m is even.
        // n*m is odd if and only if both n and m are odd.
        //
        // So, the first player wins if (n is even OR m is even).
        // Otherwise (if both n and m are odd), the second player wins.

        if (n % 2 == 0 || m % 2 == 0) {
            // If n or m is even, then n*m is even.
            // This means (n*m - 1) is odd, so the first player wins.
            std::cout << "Yes\n";
        } else {
            // If both n and m are odd, then n*m is odd.
            // This means (n*m - 1) is even, so the second player wins.
            std::cout << "No\n";
        }
    }

    return 0; // Indicate successful program execution.
}
```