# [Daily Train (DAILY)](https://www.codechef.com/problems/DAILY)

- **Difficulty Rating**: 1222
- **Solved in**: 1 attempt(s)

---

## Problem Summary

We are given a train consisting of $N$ cars, where each car is represented as a string of length 54 containing `'0'` (available seat) and `'1'` (occupied seat). Each car is divided into 9 compartments (indexed from $0$ to $8$). 

For each compartment:
- The **left side** contains 4 seats. For a compartment $c$ ($0 \le c \le 8$), these seats correspond to indices $4c, 4c+1, 4c+2,$ and $4c+3$.
- The **right side** contains 2 seats. For a compartment $c$, these seats correspond to indices $54 - 1 - 2c$ and $54 - 1 - (2c + 1)$.

We need to find the total number of ways to choose $X$ seats *within a single compartment* across all compartments in all train cars such that all chosen seats are free (`'0'`).

---

## Intuition & Mathematical Observation

1. **Independent Compartments**: The problem asks us to choose $X$ seats inside a *single compartment*. This means we can evaluate each compartment of each car independently.
2. **Counting Free Seats**: For a given compartment $c$ in a car, we count how many seats are unoccupied (i.e., contain `'0'`) out of the 6 total seats belonging to that compartment (4 on the left, 2 on the right).
3. **Combinatorics ($\binom{n}{r}$)**: If a compartment has $free\_count$ available seats, the number of ways to choose $X$ seats from them is given by the binomial coefficient $\binom{free\_count}{X}$. If $X > free\_count$, this value is simply $0$.
4. **Total Summation**: We iterate through all $N$ cars, and for each car, through all 9 compartments, compute the number of ways to choose $X$ seats for that compartment, and accumulate the result into a total sum.

---

## Complexity Analysis

- **Time Complexity**: 
  - There are $N$ cars, and each car has 9 compartments.
  - Checking the 6 seats per compartment takes $O(1)$ time.
  - Computing $\binom{n}{X}$ takes $O(X)$ time, where $X \le 6$, which is also effectively $O(1)$.
  - Thus, the overall time complexity is **$O(N)$**, where $N$ is the number of train cars (typically very small, e.g., $N \le 100$).

- **Space Complexity**: 
  - We store the $N$ strings representing the cars, which takes **$O(N)$** space.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

// Function to compute combinations: nCr
long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    if (r == 0 || r == n) return 1;
    if (r > n / r) r = n - r;
    long long ans = 1;
    for (int i = 1; i <= r; ++i) {
        ans = ans * (n - i + 1) / i;
    }
    return ans;
}

int main() {
    // Optimize standard I/O operations for performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int X, N;
    if (!(cin >> X >> N)) return 0;

    vector<string> cars(N);
    for (int i = 0; i < N; ++i) {
        cin >> cars[i];
    }

    long long total_ways = 0;

    // Each car has 9 compartments
    for (int i = 0; i < N; ++i) {
        string s = cars[i];
        for (int c = 0; c < 9; ++c) {
            int free_count = 0;
            
            // Check 4 seats on the left for compartment c
            for (int k = 0; k < 4; ++k) {
                int seat_idx = 4 * c + k;
                if (s[seat_idx] == '0') {
                    free_count++;
                }
            }
            
            // Check 2 seats on the right for compartment c
            int right1 = 54 - 1 - 2 * c;
            int right2 = 54 - 1 - (2 * c + 1);
            if (s[right1] == '0') free_count++;
            if (s[right2] == '0') free_count++;

            // Add the number of ways to choose X free seats from this compartment
            total_ways += nCr(free_count, X);
        }
    }

    cout << total_ways << "\n";

    return 0;
}
```