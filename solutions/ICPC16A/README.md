# [Help Lost Robot! (ICPC16A)](https://www.codechef.com/problems/ICPC16A)

- **Difficulty Rating**: -1
- **Solved in**: 1 attempt(s)

---

## Problem Summary
A robot is located at a starting coordinate $(x_1, y_1)$ on a 2D Cartesian plane and needs to reach a destination coordinate $(x_2, y_2)$. The robot can only move in one of the four cardinal directions: **up** ($y$ increases), **down** ($y$ decreases), **right** ($x$ increases), or **left** ($x$ decreases). 

The movement is valid only if the robot moves along a straight horizontal or vertical line directly toward the destination. If the destination does not lie on the same horizontal or vertical line as the starting point (meaning both the $x$ and $y$ coordinates differ), the robot cannot reach it directly, and we should output `sad`. Otherwise, we need to output the correct directional command (`up`, `down`, `left`, or `right`).

---

## Intuition & Mathematical Observation
To determine the robot's movement, we compare the starting coordinates $(x_1, y_1)$ with the target coordinates $(x_2, y_2)$:

1. **Same X-coordinate ($x_1 = x_2$):** 
   - The robot moves vertically.
   - If $y_2 > y_1$, the robot must move **up**.
   - If $y_2 < y_1$, the robot must move **down**. *(Note: The problem constraints or input guarantees distinct start and end points when aligned).*

2. **Same Y-coordinate ($y_1 = y_2$):** 
   - The robot moves horizontally.
   - If $x_2 > x_1$, the robot must move **right**.
   - If $x_2 < x_1$, the robot must move **left**.

3. **Neither coordinate matches ($x_1 \neq x_2$ and $y_1 \neq y_2$):** 
   - The destination is diagonally or arbitrarily offset, requiring diagonal or multi-step movement, which is not allowed in a single step. Thus, the output is **`sad`**.

---

## Complexity Analysis

- **Time Complexity:** $\mathcal{O}(1)$ per test case. The solution uses a few basic conditional checks, making it extremely fast. For $T$ test cases, the total time complexity is $\mathcal{O}(T)$.
- **Space Complexity:** $\mathcal{O}(1)$ auxiliary space, as only a few integer variables are used to store coordinates.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;

    if (x1 == x2) {
        if (y2 > y1) {
            cout << "up\n";
        } else {
            cout << "down\n";
        }
    } else if (y1 == y2) {
        if (x2 > x1) {
            cout << "right\n";
        } else {
            cout << "left\n";
        }
    } else {
        cout << "sad\n";
    }
}

int main() {
    // Optimize standard input/output streams for speed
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