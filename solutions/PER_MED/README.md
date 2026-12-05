# [Permutation And Median (PER_MED)](https://www.codechef.com/problems/PER_MED)

- **Difficulty Rating**: 1318
- **Solved in**: 1 attempt(s)

---

## Problem Summary

We are given an integer $N$. We need to construct a permutation $P$ of length $N$ (consisting of integers from $1$ to $N$) such that for every prefix of length $i$ (where $1 \le i \le N$), the $i$-th element of the permutation, $P[i]$, is equal to the median of the prefix $P[1 \dots i]$.

The median for a prefix of length $i$ is defined as:
- If $i$ is odd, the middle element when the prefix is sorted (i.e., at index $\frac{i+1}{2}$).
- If $i$ is even, the element at index $\frac{i}{2}$ in the 1-based sorted order (the smaller of the two middle elements).

---

## Intuition & Mathematical Observation

To satisfy the condition that $P[i]$ is the median of the prefix $P[1 \dots i]$, we can build the permutation step-by-step from left to right using a two-pointer approach. 

By observing the required medians for small values of $N$, a constructive pattern emerges:
- For $N = 1$: `[1]`
- For $N = 2$: `[2, 1]`
- For $N = 3$: `[3, 1, 2]`
- For $N = 4$: `[4, 1, 3, 2]`

The general pattern alternates between taking the largest available element (`right`) and the smallest available element (`left`):
1. **Even indices (0-indexed)**: Pick the largest remaining number (`right--`).
2. **Odd indices (0-indexed)**: Pick the smallest remaining number (`left++`).

This strategy ensures that as elements are added, the median of the growing subset naturally lands on the exact value placed at that position.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, as we iterate through the array of size $N$ once to construct the permutation and once to print it.
- **Space Complexity**: $\mathcal{O}(N)$ to store the permutation of size $N$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    vector<int> p(n);
    int left = 1, right = n;
    
    // Construct the permutation using a two-pointer approach alternating 
    // between the maximum and minimum available values.
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) {
            p[i] = right--;
        } else {
            p[i] = left++;
        }
    }
    
    // Print the resulting permutation
    for (int i = 0; i < n; i++) {
        cout << p[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
}

int main() {
    // Optimize standard I/O operations for performance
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