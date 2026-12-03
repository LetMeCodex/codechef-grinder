# [Maximum Pairwise Modular Sum (MXMODSUM)](https://www.codechef.com/problems/MXMODSUM)

- **Difficulty Rating**: 1370
- **Solved in**: 1 attempt(s)

---

## Problem Summary
Given an array $A$ of $N$ integers and a positive integer $M$, we need to find the maximum possible value of the expression:
$$A_i + A_j + ((A_i - A_j) \bmod M)$$
over all possible indices $1 \le i, j \le N$ (where $i$ and $j$ can be the same or different).

---

## Intuition & Mathematical Observation

1. **Asymmetry of the Expression**: 
   The expression $A_i + A_j + ((A_i - A_j) \bmod M)$ is not symmetric with respect to $i$ and $j$. 

2. **Maximizing Elements**: 
   To maximize the sum $A_i + A_j + ((A_i - A_j) \bmod M)$, we generally want both $A_i$ and the term $(A_i - A_j) \bmod M$ to be as large as possible. 
   - Maximizing $A_i$ strongly suggests that $A_i$ should be the largest element in the array ($A_{max}$).
   - Similarly, to maximize when $A_j$ takes the primary role in the subtraction or bounds, we should also check the case where $A_j$ is the largest element ($A_{max}$).

3. **Reducing the Search Space**:
   - Instead of checking all $O(N^2)$ pairs of $(i, j)$, we can sort the array so that the maximum element is easily accessible at $A[N-1]$.
   - We only need to consider two main scenarios:
     1. Fix $A_i = A[N-1]$ (the maximum element) and iterate over all possible values of $A_j$ in the array.
     2. Fix $A_j = A[N-1]$ (the maximum element) and iterate over all possible values of $A_i$ in the array.

This optimization reduces the time complexity from $O(N^2)$ to $O(N \log N)$ (due to sorting) or $O(N)$ per test case.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N \log N)$ per testcase, dominated by sorting the array. The subsequent linear scans take $\mathcal{O}(N)$ time.
- **Space Complexity**: $\mathcal{O}(N)$ to store the array elements.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    long long m;
    cin >> n >> m;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    
    // Sort the array to easily pick the largest elements
    sort(a.begin(), a.end());
    
    long long ans = 0;
    
    // Scenario 1: Fix A_i as the maximum element (a[n-1]) and iterate over all A_j
    long long ai = a[n-1];
    for (int j = 0; j < n; ++j) {
        long long aj = a[j];
        long long rem = (ai - aj) % m;
        if (rem < 0) rem += m;
        ans = max(ans, ai + aj + rem);
    }
    
    // Scenario 2: Fix A_j as the maximum element (a[n-1]) and iterate over all A_i
    long long aj = a[n-1];
    for (int i = 0; i < n; ++i) {
        long long ai_val = a[i];
        long long rem = (ai_val - aj) % m;
        if (rem < 0) rem += m;
        ans = max(ans, ai_val + aj + rem);
    }
    
    cout << ans << "\n";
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