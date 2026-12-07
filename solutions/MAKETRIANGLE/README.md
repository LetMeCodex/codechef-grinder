# [Make Triangle (MAKETRIANGLE)](https://www.codechef.com/problems/MAKETRIANGLE)

- **Difficulty Rating**: 714
- **Solved in**: 1 attempt(s)

---

## Problem Summary
Given three side lengths $X$, $Y$, and $Z$, we want to make them form a valid triangle. We are allowed to perform an operation where we can increment any side length by $1$ any number of times. We need to find the minimum number of total increments required so that the three sides can form a non-degenerate triangle.

---

## Intuition & Mathematical Observation
According to the **Triangle Inequality Theorem**, three side lengths $A$, $B$, and $C$ can form a triangle if and only if the sum of the lengths of any two sides is strictly greater than the length of the third side:
1. $A + B > C$
2. $B + C > A$
3. $A + C > B$

To simplify the problem, we can sort the three side lengths in non-decreasing order such that $A \le B \le C$. 
Once sorted:
- The inequalities $B + C > A$ and $A + C > B$ will automatically hold true because $C$ is the largest side and is already greater than or equal to $A$ and $B$.
- Therefore, the only condition we need to check and satisfy is:
  $$A + B > C$$

If $A + B \le C$, the sides do not form a triangle. To fix this with the minimum number of increments, we should increase the sum $A + B$ until it strictly exceeds $C$. The minimum number of increments required to make $A + B > C$ when $A + B \le C$ is given by:
$$\text{moves} = C - (A + B) + 1$$

If $A + B > C$ initially, no operations are needed ($\text{moves} = 0$).

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per test case. Sorting an array of size 3 and performing basic arithmetic operations takes constant time. For $T$ test cases, the total time complexity is $\mathcal{O}(T)$, which easily executes within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, as we only use a fixed-size array and a few variables.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long X, Y, Z;
    cin >> X >> Y >> Z;

    long long moves = 0;

    // Store sides in an array and sort them such that arr[0] <= arr[1] <= arr[2]
    long long arr[3] = {X, Y, Z};
    sort(arr, arr + 3);
    
    // Check the triangle inequality for the sorted sides: arr[0] + arr[1] > arr[2]
    if (arr[0] + arr[1] <= arr[2]) {
        moves = arr[2] - (arr[0] + arr[1]) + 1;
    } else {
        moves = 0;
    }
    
    cout << moves << "\n";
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