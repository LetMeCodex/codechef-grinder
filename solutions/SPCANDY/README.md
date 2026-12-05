# [Splitting Candies (SPCANDY)](https://www.codechef.com/problems/SPCANDY)
- **Difficulty Rating**: 1314
- **Solved in**: 1 attempt(s)

---

## Problem Summary

Chef has $N$ candies and wants to distribute them equally among $K$ students. If the candies cannot be divided evenly, the leftover candies are kept by the teacher. 

We need to find two values for each test case:
1. The maximum number of candies each student gets.
2. The number of candies left with the teacher.

If there are no students ($K = 0$) and Chef has $N$ candies, the students cannot receive any candies, meaning all $N$ candies remain with the teacher.

---

## Intuition & Mathematical Observation

1. **Division by Zero Edge Case**: 
   If $K = 0$, division is undefined. According to the problem constraints and logic, if there are $0$ students, each student gets $0$ candies, and the teacher keeps all $N$ candies.

2. **Standard Division**:
   If $K > 0$:
   - The number of candies each student receives is given by the integer division $N / K$.
   - The remainder (candies left with the teacher) is given by the modulo operation $N \% K$.

3. **Data Types**:
   The values of $N$ and $K$ can be quite large (up to the limits of standard 64-bit integers), so we must use `long long` in C++ to prevent integer overflow.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per testcase. Since there are $T$ test cases, the total time complexity is $\mathcal{O}(T)$, which easily executes well within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ as we only use a few variables to store the inputs and results.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    // Optimize standard input/output streams for competitive programming
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (cin >> t) {
        while (t--) {
            long long n, k;
            cin >> n >> k;
            
            // Edge case: Division by zero is not possible
            if (k == 0) {
                cout << 0 << " " << n << "\n";
            } else {
                long long each = n / k;
                long long teacher = n % k;
                cout << each << " " << teacher << "\n";
            }
        }
    }

    return 0;
}
```