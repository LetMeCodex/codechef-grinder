# [Cut the Board (CUTBOARD)](https://www.codechef.com/problems/CUTBOARD)
- **Difficulty Rating**: 1081
- **Solved in**: 1 attempt(s)

## Problem Summary
We are given a grid (board) of dimensions $N \times m$ (where $N$ is the number of rows and $M$ is the number of columns). We want to find the maximum number of internal edges we can cut such that the board remains **connected** as a single piece (i.e., it does not split into two or more separate pieces).

## Intuition & Mathematical Observation
An $N \times M$ grid can be viewed as a graph where each cell is a node, and edges exist between adjacent cells. 
- A full grid of size $N \times M$ has $N$ rows and $M$ columns of cells, which contains a total of $N \times M$ vertices and $(N-1)M + N(M-1)$ edges.
- To keep the grid connected without any cycles (i.e., forming a spanning tree of the grid graph), we need the minimum number of edges required to keep all $N \times M$ vertices connected, which is $N \times M - 1$.
- Alternatively, think of it in terms of inner grid lines: An $N \times M$ grid has $(N-1)$ horizontal internal boundary lines and $(M-1)$ vertical internal boundary lines. 
- If we consider the spanning tree approach or removing edges until we are left with a minimal connected structure (like a "comb" or a single snake-like path that visits every cell), the maximum number of edges we can remove is equal to the number of internal grid segments minus the ones we must keep. 
- More simply, every cell except the top-left one can be reached by making cuts. Specifically, the maximum number of cuts is given by the formula:
  $$\text{Maximum Cuts} = (N - 1) \times (M - 1)$$

## Complexity Analysis
- **Time Complexity**: $\mathcal{O}(1)$ per test case, as it only involves a simple arithmetic calculation. For $T$ test cases, the total time complexity is $\mathcal{O}(T)$.
- **Space Complexity**: $\mathcal{O}(1)$ as no extra memory is used beyond a few variables.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    // The maximum number of edges we can cut from an N x M grid
    // without splitting the grid into multiple pieces is (N - 1) * (M - 1).
    cout << (n - 1) * (m - 1) << "\n";
}

int main() {
    // Fast I/O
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