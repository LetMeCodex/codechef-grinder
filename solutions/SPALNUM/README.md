# [Sum of palindromic numbers (SPALNUM)](https://www.codechef.com/problems/SPALNUM)

- **Difficulty Rating**: 1230
- **Solved in**: 1 attempt(s)

## Problem Summary
The problem requires us to find the sum of all palindromic numbers within a given inclusive range $[L, R]$. A number is considered palindromic if it reads the same forwards and backwards (e.g., $121$, $44$, $7$). For each test case, we are given $L$ and $R$, and we need to output the sum of these palindromic numbers.

## Intuition & Mathematical Observation
1. **Palindromic Check**: To determine if a number is a palindrome, we can reverse its digits mathematically. If the reversed number is equal to the original number, it is a palindrome.
2. **Brute Force Approach**: Given the constraints typical for this difficulty level, iterating through every number from $L$ to $R$, checking if it's a palindrome, and accumulating the sum is efficient enough for each test case.
3. **Fast I/O**: Since there can be multiple test cases, using `ios_base::sync_with_stdio(false); cin.tie(NULL);` ensures that input/output operations do not become a bottleneck.

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}((R - L + 1) \cdot \log_{10}(R))$ per testcase. For each number in the range, we perform digit extraction proportional to the number of digits ($\log_{10}(R)$). Given standard problem constraints, this easily runs within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$. Only a few variables (`original`, `reversed`, `sum`) are used, requiring constant extra space.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

// Function to check if a number is palindromic
bool isPalindrome(int n) {
    int original = n;
    int reversed = 0;
    while (n > 0) {
        reversed = reversed * 10 + (n % 10);
        n /= 10;
    }
    return original == reversed;
}

void solve() {
    int l, r;
    cin >> l >> r;
    long long sum = 0;
    for (int i = l; i <= r; ++i) {
        if (isPalindrome(i)) {
            sum += i;
        }
    }
    cout << sum << "\n";
}

int main() {
    // Optimize standard I/O operations for performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    
    return 0;
}
```