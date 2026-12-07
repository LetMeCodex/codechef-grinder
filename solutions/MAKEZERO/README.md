# [Make them Zero (MAKEZERO)](https://www.codechef.com/problems/MAKEZERO)

- **Difficulty Rating**: 1320
- **Solved in**: 1 attempt(s)

---

## Problem Summary

We are given an array $A$ consisting of $N$ integers. In one operation, we can choose any non-negative integer $K$ and a subset of the array elements, and subtract $2^K$ from each element in the chosen subset. We want to find the **minimum number of operations** required to make all elements in the array equal to $0$.

---

## Intuition & Mathematical Observation

1. **Operation Effect**: Subtracting $2^K$ from a number is equivalent to clearing (turning off) the $K$-th bit in its binary representation (if that bit is set).
2. **Subset Selection**: Since we can apply the operation to *any* subset of the array simultaneously, we can target any bit position $K$ across all elements in the array at once. 
3. **Bitwise OR insight**: 
   - If a specific bit position $K$ is set in *at least one* number in the array, we must perform an operation targeting the $K$-th bit to clear it.
   - Because we can select a subset, we can simultaneously subtract $2^K$ from all numbers that currently have their $K$-th bit set in a single operation.
   - Therefore, the minimum number of operations required to clear a specific bit $K$ across the entire array is simply **1** (as long as at least one element has the $K$-th bit set).
4. **Conclusion**: The total minimum number of operations is equal to the total number of unique bit positions that are set across all elements in the array. This is precisely the **number of set bits in the bitwise OR** of all elements in the array.

---

## Complexity Analysis

- **Time Complexity**: 
  - Reading the input and computing the bitwise OR of all $N$ elements takes $O(N)$ time.
  - Counting the set bits using `__builtin_popcount` takes $O(1)$ time.
  - Overall Time Complexity per test case: **$O(N)$**, which easily fits within the time limit for $T$ test cases.

- **Space Complexity**: 
  - We store the array of size $N$, which takes $O(N)$ space. (This can even be optimized to $O(1)$ by processing elements on the fly, but $O(N)$ is well within memory limits).
  - Overall Space Complexity: **$O(N)$**.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    int bitwise_or = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        bitwise_or |= a[i];
    }
    
    // The minimum number of operations is simply the number of set bits 
    // in the bitwise OR of all elements in the array.
    int ans = __builtin_popcount(bitwise_or);
    cout << ans << "\n";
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