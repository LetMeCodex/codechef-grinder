# [Equal Chocolates (SNCO)](https://www.codechef.com/problems/SNCO)

- **Difficulty Rating**: -1
- **Solved in**: 1 attempt(s)

---

## Problem Summary
The problem asks us to determine whether two sets of chocolate boxes contain an equal total number of chocolates. We are given the number of boxes and the number of chocolates per box for two different brands (or types):
- Brand 1 has $A$ boxes, each containing $X$ chocolates.
- Brand 2 has $B$ boxes, each containing $Y$ chocolates.

We need to output `"YES"` if the total number of chocolates from both brands is equal ($A \times X = B \times Y$), and `"NO"` otherwise.

---

## Intuition & Mathematical Observation
1. **Total Calculation**: The total number of chocolates for the first type is simply the product of the number of boxes and the chocolates per box: $\text{total}_1 = A \times X$. Similarly, for the second type, the total is $\text{total}_2 = B \times Y$.
2. **Comparison**: We compare $\text{total}_1$ and $\text{total}_2$ directly. 
3. **Data Types**: Since the product of large integers can exceed the limit of standard 32-bit integers, we use `long long` to prevent potential integer overflow.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ — The solution performs a constant number of arithmetic operations and comparisons.
- **Space Complexity**: $\mathcal{O}(1)$ — Only a few primitive `long long` variables are used to store the input and intermediate products.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    // Optimize standard I/O operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    long long A, X, B, Y;
    if (cin >> A >> X >> B >> Y) {
        long long total1 = A * X;
        long long total2 = B * Y;
        
        if (total1 == total2) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    
    return 0;
}
```