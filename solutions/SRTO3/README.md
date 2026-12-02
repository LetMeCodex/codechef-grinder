# [ORST (SRTO3)](https://www.codechef.com/problems/SRTO3)

- **Difficulty Rating**: 1278
- **Solved in**: 1 attempt(s)

---

## Problem Summary

We are given an array $A$ of size $N$ and another array $B$ of size $M$. We perform a sequence of operations based on the elements of array $B$. For each element $B_j$ in $B$ (from $j = 1$ to $M$), we sort the suffix of array $A$ of length $B_j$ (i.e., the elements from index $N - B_j$ to $N - 1$). 

Our goal is to find the lexicographically largest possible array $A$ after applying all operations given in $B$ in the specified order.

---

## Intuition & Mathematical Observation

When we sort a suffix of length $k$, the elements within that suffix are arranged in non-decreasing order, meaning the largest elements end up at the rightmost end of the suffix (near the end of the array).

Notice that if we have two suffix-sorting operations of lengths $B_x$ and $B_y$ where $B_x \le B_y$, the suffix of length $B_x$ is entirely contained within the suffix of length $B_y$. When we subsequently sort the larger suffix of length $B_y$, any relative ordering previously established by sorting the smaller suffix of length $B_x$ may be rearranged and is ultimately subsumed by the larger sort.

Therefore, applying a suffix sort of a smaller length followed by a larger length is redundant; only the maximum suffix length among all elements in $B$ truly dictates the final sorted region. To maximize the array, we only need to care about the **maximum value** in array $B$, let's call it $\max(B)$. 

Sorting the suffix of length $\max(B)$ directly achieves the exact same final state as performing all individual operations in sequence.

---

## Complexity Analysis

- **Time Complexity**: 
  - Reading the input takes $O(N + M)$ time.
  - Finding the maximum element in $B$ takes $O(M)$ time.
  - Sorting the suffix of size $\max(B)$ takes $O(N \log N)$ time in the worst case (when $\max(B) = N$).
  - Printing the output takes $O(N)$ time.
  - Overall Time Complexity per test case: **$O(N \log N + M)$**, which easily runs within the time limit for standard constraints.

- **Space Complexity**: 
  - Storing the array $A$ requires $O(N)$ space.
  - Overall Space Complexity per test case: **$O(N)$**.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    
    int max_b = 0;
    for (int i = 0; i < m; i++) {
        int b;
        cin >> b;
        max_b = max(max_b, b);
    }
    
    // Sorting the suffix of length max_b is equivalent to sorting 
    // the entire sequence of operations because any smaller suffix 
    // is fully contained within the suffix of length max_b.
    sort(a.end() - max_b, a.end());
    
    for (int i = 0; i < n; i++) {
        cout << a[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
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