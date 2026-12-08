# [Unit GCD (UNITGCD)](https://www.codechef.com/problems/UNITGCD)

- **Difficulty Rating**: -1
- **Solved in**: 2 attempt(s)

---

## Problem Summary

Given $N$ pages in a book (numbered from $1$ to $N$), we need to divide these pages into the maximum possible number of days such that the page numbers read on any single day are pairwise coprime (i.e., the greatest common divisor of any two page numbers assigned to the same day is $1$). 

We are required to output the maximum number of days (which will be the number of disjoint subsets), followed by the size of each subset and the elements contained in it.

---

## Intuition & Mathematical Observation

To maximize the number of days, we want to make the number of subsets as large as possible. Since two consecutive numbers $(x, x+1)$ are always coprime ($\gcd(x, x+1) = 1$), we can greedily pair up consecutive integers. 

Let's look at the constraints and small cases:
- If $N = 1$, we can only have $1$ day containing `{1}`.
- If $N = 2$, we can have $1$ day containing `{1, 2}`.
- If $N = 3$, we can have $1$ day containing `{1, 2, 3}`.

For $N \ge 4$:
- The maximum number of days we can possibly form is $\lfloor N/2 \rfloor$.
- If $N$ is even, we can group:
  - Day 1: `{1, 2}`
  - Subsequent days: `{3, 4}`, `{5, 6}`, ..., `{N-1, N}`
- If $N$ is odd, putting `{1, 2}` leaves an odd number of elements. Instead, we can group the first day as `{1, 2, N}` (since $\gcd(1, 2) = 1$, $\gcd(2, N) = 1$ for odd $N$ works, or more simply, $1$ is coprime with everything, and we just need to ensure the elements within the set are pairwise coprime. Actually, since $1$ is in the set, $\gcd(1, \text{anything}) = 1$, so any set containing $1$ is valid as long as the remaining elements are coprime. To keep it clean: `{1, 2, N}` works because $\gcd(1,2)=1$, $\gcd(1,N)=1$, and $\gcd(2, N)=0$ is false since $N$ is odd, so $\gcd(2, N)=1$).
- Then, the remaining elements from $3$ to $N-1$ are even in count and can be paired as consecutive integers: `{3, 4}`, `{5, 6}`, ..., `{N-2, N-1}`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, as we iterate through the numbers from $1$ to $N$ to print the subsets. Across all test cases, the time complexity is $\mathcal{O}(\sum N)$, which easily runs within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, since we directly print the output without storing the subsets in memory.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;

    if (n == 1) {
        cout << 1 << "\n";
        cout << "1 1\n";
        return;
    }
    if (n == 2) {
        cout << 1 << "\n";
        cout << "2 1 2\n";
        return;
    }
    if (n == 3) {
        cout << 1 << "\n";
        cout << "3 1 2 3\n";
        return;
    }

    // For n >= 4
    cout << n / 2 << "\n";

    if (n % 2 != 0) {
        cout << "3 1 2 " << n << "\n";
        for (int i = 3; i < n; i += 2) {
            cout << "2 " << i << " " << i + 1 << "\n";
        }
    } else {
        cout << "2 1 2\n";
        for (int i = 3; i < n; i += 2) {
            cout << "2 " << i << " " << i + 1 << "\n";
        }
    }
}

int main() {
    // Optimize standard I/O operations for speed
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