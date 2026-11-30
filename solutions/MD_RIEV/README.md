# [Palindromic Prime Numbers (MD_RIEV)](https://www.codechef.com/problems/MD_RIEV)
- **Difficulty Rating**: 1253
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks us to determine, for a given integer `N`, the count of palindromic prime numbers with an even number of digits and the count of palindromic prime numbers with an odd number of digits, among the first `N` palindromic prime numbers. We need to output these two counts separated by a space.

## Intuition & Mathematical Observation

The core of this problem lies in a specific number theory property concerning palindromic prime numbers. Let's list the first few palindromic primes:
1.  **2** (1 digit - odd number of digits)
2.  **3** (1 digit - odd number of digits)
3.  **5** (1 digit - odd number of digits)
4.  **7** (1 digit - odd number of digits)
5.  **11** (2 digits - even number of digits)
6.  **101** (3 digits - odd number of digits)
7.  **131** (3 digits - odd number of digits)
8.  **151** (3 digits - odd number of digits)
... and so on.

A crucial mathematical observation is that **the only palindromic prime number with an even number of digits is 11**.

Here's why:
Consider any palindromic number with an even number of digits. Let the number of digits be $2k$.
Such a number can be represented as $d_1 d_2 \dots d_k d_k \dots d_2 d_1$.
A well-known divisibility rule states that a number is divisible by 11 if and only if the alternating sum of its digits is divisible by 11.
For a palindromic number with an even number of digits, the alternating sum of its digits is always 0:
$d_1 - d_2 + d_3 - \dots + d_k - d_k + \dots - d_2 + d_1 = 0$.
Since 0 is divisible by 11, any palindromic number with an even number of digits is divisible by 11.

If a number is divisible by 11 and is also a prime number, it must be 11 itself. Any other number divisible by 11 (e.g., 22, 33, 121, etc.) would have 11 as a factor and thus be composite.
The number 11 itself is a prime number and has 2 digits (an even number of digits).

Therefore, we can conclude:
*   All palindromic numbers with an even number of digits (and greater than 11) are composite (divisible by 11).
*   The only palindromic prime number with an even number of digits is **11**.

With this property, the problem becomes straightforward:
We need to count how many of the first `N` palindromic primes have an even number of digits and how many have an odd number of digits.

1.  **If `N < 5`**: The first `N` palindromic primes will be chosen from {2, 3, 5, 7}. None of these is 11. Thus, all `N` palindromic primes will have an odd number of digits.
    *   Count of even-digit palindromic primes = 0
    *   Count of odd-digit palindromic primes = `N`

2.  **If `N >= 5`**: The first `N` palindromic primes will include 11. Since 11 is the *only* even-digit palindromic prime, there will be exactly one such number among the first `N`. The remaining `N-1` palindromic primes must all have an odd number of digits.
    *   Count of even-digit palindromic primes = 1
    *   Count of odd-digit palindromic primes = `N - 1`

This logic directly translates into the simple `if-else` condition in the solution code.

## Complexity Analysis

*   **Time Complexity**: $O(T)$
    The program reads `T` test cases. For each test case, it performs a constant number of operations: reading `N`, an `if-else` check, and printing two integers. These operations take $O(1)$ time. Therefore, the total time complexity is directly proportional to the number of test cases, $O(T)$.

*   **Space Complexity**: $O(1)$
    The program uses a few integer variables (`T`, `N`) to store input and loop counters. The memory usage does not depend on the input size `N` or `T` beyond a constant amount. Hence, the space complexity is $O(1)$.

## Solution Code

```cpp
#include <iostream> // Required for standard input/output operations

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This is a common practice in competitive programming.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T; // Variable to store the number of test cases
    std::cin >> T; // Read the number of test cases from input

    // Loop through each test case
    while (T--) {
        int N; // Variable to store the input integer N for the current test case
        std::cin >> N; // Read N from input

        // Apply the derived number theory property:
        // The only palindromic prime number with an even number of digits is 11.
        //
        // The first few palindromic primes are:
        // 1st: 2 (1 digit, odd)
        // 2nd: 3 (1 digit, odd)
        // 3rd: 5 (1 digit, odd)
        // 4th: 7 (1 digit, odd)
        // 5th: 11 (2 digits, even)
        //
        // If N is less than 5, the number 11 is not among the first N palindromic primes.
        // In this scenario, all N palindromic primes considered will have an odd number of digits.
        // So, the count of even-digit palindromic primes is 0, and odd-digit is N.
        if (N < 5) {
            std::cout << 0 << " " << N << "\n";
        } 
        // If N is 5 or greater, the number 11 is included in the first N palindromic primes.
        // Since 11 is the only even-digit palindromic prime, there will be exactly 1 even-digit one.
        // The remaining N-1 palindromic primes must all have an odd number of digits.
        else {
            std::cout << 1 << " " << N - 1 << "\n";
        }
    }

    return 0; // Indicate successful program execution
}
```