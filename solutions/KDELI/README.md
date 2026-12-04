# [Maximum Deliciousness (KDELI)](https://www.codechef.com/problems/KDELI)

- **Difficulty Rating**: 1263
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given $N$ items, each with a certain deliciousness value stored in an array $A$. We need to select items such that we maximize the total deliciousness. 

The selection process is governed by two parameters, $K$ and $L$:
1. We start by picking the $L$-th item (1-indexed).
2. After that, we keep picking every $K$-th item (i.e., items at positions $L$, $L + K$, $L + 2K$, and so on, as long as they exist within the bounds of the array).

We need to output the maximum possible total deliciousness we can achieve by choosing the items optimally (which implies we should strategically assign the available deliciousness values to the positions).

---

## Intuition & Mathematical Observation
To maximize the sum of selected items, we want the largest available deliciousness values to be placed at the positions that get picked. 

1. **Sorting**: If we sort the deliciousness values of all items in **descending order**, the most delicious items will appear first.
2. **Indices to Pick**: According to the problem statement, the 1-indexed positions we pick are $L, L + K, L + 2K, \dots$. In 0-indexed terms, these correspond to indices:
   $$(L - 1), (L - 1 + K), (L - 1 + 2K), \dots < N$$
3. **Greedy Choice**: Since we sorted the array in descending order, the item at index $0$ is the largest, index $1$ is the second largest, and so on. To maximize our total sum, we simply sum up the elements in our sorted array located at the chosen 0-indexed positions: `l - 1`, `l - 1 + k`, `l - 1 + 2k`, and so forth.

---

## Complexity Analysis

- **Time Complexity**: 
  - Reading the input takes $O(N)$ time.
  - Sorting the array of size $N$ takes $O(N \log N)$ time.
  - The loop to accumulate the sum runs at most $\frac{N}{K}$ times, which takes $O(\frac{N}{K})$ time.
  - Overall Time Complexity per test case: **$O(N \log N)$**, which easily passes within the time limit for standard constraints.

- **Space Complexity**: 
  - We use a vector of size $N$ to store the deliciousness values.
  - Overall Space Complexity: **$O(N)$** to store the array.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, k, l;
    cin >> n >> k >> l;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // Sort the deliciousness in descending order
    sort(a.rbegin(), a.rend());

    long long total_deliciousness = 0;
    
    // We pick the 0-indexed items: (L - 1), (L - 1 + K), (L - 1 + 2K), ...
    for (int i = l - 1; i < n; i += k) {
        total_deliciousness += a[i];
    }

    cout << total_deliciousness << "\n";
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