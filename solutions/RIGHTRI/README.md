# [Chef and The Right Triangles (RIGHTRI)](https://www.codechef.com/problems/RIGHTRI)

- **Difficulty Rating**: 1275
- **Solved in**: 1 attempt(s)

---

## Problem Summary
The problem asks us to count how many triangles out of a given set of $N$ triangles are **right-angled**. Each triangle is defined by the coordinates of its three vertices in a 2D Cartesian coordinate system: $(x_1, y_1)$, $(x_2, y_2)$, and $(x_3, y_3)$.

---

## Intuition & Mathematical Observation

1. **Distance Formula (Squared)**: 
   The Euclidean distance between two points $(x_a, y_a)$ and $(x_b, y_b)$ is given by $\sqrt{(x_a - x_b)^2 + (y_a - y_b)^2}$. To avoid floating-point inaccuracies and performance overheads associated with square roots, we can work entirely with the **squared lengths** of the sides.
   
   Let the squared lengths of the three sides of the triangle be:
   - $d_1 = (x_1 - x_2)^2 + (y_1 - y_2)^2$
   - $d_2 = (x_2 - x_3)^2 + (y_2 - y_3)^2$
   - $d_3 = (x_3 - x_1)^2 + (y_3 - y_1)^2$

2. **Pythagorean Theorem**: 
   A triangle is a right-angled triangle if and only if the sum of the squares of the two shorter sides equals the square of the longest side. Using our squared side lengths, this condition simplifies to checking whether any of the following three equations holds true:
   - $d_1 + d_2 = d_3$
   - $d_2 + d_3 = d_1$
   - $d_3 + d_1 = d_2$

3. **Data Types**: 
   Since the coordinates can be large enough that their differences squared might exceed standard 32-bit integer limits, we use `long long` for coordinate differences and squared distances to prevent integer overflow.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ where $N$ is the number of triangles. For each triangle, we perform a constant number of basic arithmetic operations (subtractions, multiplications, and additions), which takes $\mathcal{O}(1)$ time per test case.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, as we process each triangle on the fly without storing all coordinates or triangles in memory.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    // Optimize standard input/output streams for faster execution
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    int rightTrianglesCount = 0;

    while (n--) {
        long long x1, y1, x2, y2, x3, y3;
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;

        // Calculate squared lengths of the three sides
        // Side A: between (x1, y1) and (x2, y2)
        long long d1 = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
        // Side B: between (x2, y2) and (x3, y3)
        long long d2 = (x2 - x3) * (x2 - x3) + (y2 - y3) * (y2 - y3);
        // Side C: between (x3, y3) and (x1, y1)
        long long d3 = (x3 - x1) * (x3 - x1) + (y3 - y1) * (y3 - y1);

        // Check Pythagoras theorem (d1 + d2 == d3 or d2 + d3 == d1 or d3 + d1 == d2)
        if (d1 + d2 == d3 || d2 + d3 == d1 || d3 + d1 == d2) {
            rightTrianglesCount++;
        }
    }

    cout << rightTrianglesCount << "\n";

    return 0;
}
```