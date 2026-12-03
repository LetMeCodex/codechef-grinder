# [Find Your Gift (GIFTSRC)](https://www.codechef.com/problems/GIFTSRC)

- **Difficulty Rating**: 1157
- **Solved in**: 1 attempt(s)

---

## Problem Summary

Chef is standing at the origin $(0, 0)$ of a 2D plane and receives a sequence of moves represented by a string containing characters `'L'` (Left), `'R'` (Right), `'U'` (Up), and `'D'` (Down). 

However, Chef has a peculiar habit: **he ignores any consecutive move that belongs to the same axis** as the last successfully executed move. 
- Moves `'L'` and `'R'` belong to the **Horizontal ($\text{H}$)** axis.
- Moves `'U'` and `'D'` belong to the **Vertical ($\text{V}$)** axis.

This means if Chef makes a move along the horizontal axis, he will completely ignore all subsequent horizontal moves until he makes at least one vertical move. The same rule applies symmetrically for vertical moves.

We need to find Chef's final coordinates $(x, y)$ after processing all the moves in the given sequence.

---

## Intuition & Mathematical Observation

To simulate Chef's movement correctly while respecting his rules, we can maintain:
1. His current position `(x, y)` initialized to `(0, 0)`.
2. The axis of the last executed move (`last_axis`), which can be `'H'` (Horizontal), `'V'` (Vertical), or `'N'` (None, initially).

For each character in the move string:
1. Determine its corresponding axis (`'H'` for `'L'` and `'R'`, `'V'` for `'U'` and `'D'`).
2. Compare the current move's axis with `last_axis`.
3. If the current axis is **different** from `last_axis`:
   - Update the coordinates `(x, y)` based on the move (`'L'` decreases $x$, `'R'` increases $x$, `'U'` increases $y$, `'D'` decreases $y$).
   - Update `last_axis` to the current move's axis.
4. If the current axis is the **same** as `last_axis`, we simply ignore the move.

This straightforward simulation successfully models the problem constraints without any redundant calculations.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, where $N$ is the length of the string `s`. We iterate through the string of moves exactly once, and each operation inside the loop takes $\mathcal{O}(1)$ time.
- **Space Complexity**: $\mathcal{O}(N)$ to store the input string `s` (or $\mathcal{O}(1)$ auxiliary space excluding the string storage).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    long long x = 0, y = 0;
    // 'H' means horizontal axis (L/R), 'V' means vertical axis (U/D), 'N' means none.
    char last_axis = 'N'; 

    for (int i = 0; i < n; ++i) {
        char move = s[i];
        char current_axis = 'N';

        if (move == 'L' || move == 'R') {
            current_axis = 'H';
        } else if (move == 'U' || move == 'D') {
            current_axis = 'V';
        }

        // If the current move is along a different axis than the last executed move,
        // we execute it and update the last axis.
        if (current_axis != last_axis) {
            if (move == 'L') x--;
            else if (move == 'R') x++;
            else if (move == 'U') y++;
            else if (move == 'D') y--;

            last_axis = current_axis;
        }
    }

    cout << x << " " << y << "\n";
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