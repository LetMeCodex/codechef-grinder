# [Print Pattern (PPATTERN)](https://www.codechef.com/problems/PPATTERN)
- **Difficulty Rating**: 1283
- **Solved in**: 1 attempt(s)

---

## Problem Summary
The problem asks us to generate and print an $N \times N$ matrix filled with integers from $1$ to $N^2$. The numbers must be filled sequentially along the anti-diagonals (i.e., diagonals running from top-right to bottom-left), starting from the top-left corner and moving towards the bottom-right corner.

For example, when $N = 3$, the resulting matrix should look like this:
```text
1 2 4
3 5 7
6 8 9
```

---

## Intuition & Mathematical Observation
An $N \times N$ matrix contains $2N - 1$ anti-diagonals. Each anti-diagonal consists of elements where the sum of their row and column indices ($r + c$) is constant. 

To fill the matrix in the correct order (from top-left to bottom-right), we can process the anti-diagonals in two phases:
1. **Top Row Diagonals**: Start from each cell in the first row (`row = 0`, `col` from `0` to `N-1`), and traverse downwards-left (`r++`, `c--`).
2. **Right Column Diagonals**: Start from each cell in the last column (excluding the top-right corner, so `row` from `1` to `N-1`, `col = N-1`), and traverse downwards-left (`r++`, `c--`).

As we traverse each diagonal, we assign an incrementing value (`current++`) to every cell we visit.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N^2)$ 
  - Every cell in the $N \times N$ matrix is visited exactly once to assign a value, and then printed. Thus, the time taken is proportional to the number of elements in the matrix.
- **Space Complexity**: $\mathcal{O}(N^2)$ 
  - We use a 2D vector of size $N \times N$ to store the matrix elements before printing them.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    vector<vector<int>> a(n, vector<int>(n, 0));
    int current = 1;
    
    // Fill the matrix diagonal by diagonal
    // First, fill diagonals starting from the first row (col = 0 to n-1)
    for (int start_col = 0; start_col < n; ++start_col) {
        int r = 0, c = start_col;
        while (r < n && c >= 0 && c < n) {
            a[r][c] = current++;
            r++;
            c--;
        }
    }
    
    // Then, fill diagonals starting from the first column (row = 1 to n-1)
    for (int start_row = 1; start_row < n; ++start_row) {
        int r = start_row, c = n - 1;
        while (r < n && c >= 0 && c < n) {
            a[r][c] = current++;
            r++;
            c--;
        }
    }
    
    // Print the matrix
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << a[i][j] << (j == n - 1 ? "" : " ");
        }
        cout << "\n";
    }
}

int main() {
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