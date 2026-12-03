# [A PLUS B Remastered (APLUSB)](https://www.codechef.com/problems/APLUSB)

- **Difficulty Rating**: 1284
- **Solved in**: 1 attempt(s)

---

## Problem Summary
You are given two arrays $A$ and $B$, each of size $N$. You need to reorder the elements of both arrays such that when a new array $C$ is formed where $C_i = A_i + B_i$ for all $1 \le i \le N$, **all elements in $C$ are identical**. 

If such a rearrangement is possible, output the rearranged arrays $A$ and $B$. If it is not possible, output `-1`.

---

## Intuition & Mathematical Observation
To make all elements of the resulting array $C$ equal to a single constant value $K$, the sum of the entire array $A$ must equal the sum of the entire array $B$'s contributions in a very specific balanced way. 

If we sort array $A$ in **ascending order** and array $B$ in **descending order**, we pair the smallest element of $A$ with the largest element of $B$, the second smallest of $A$ with the second largest of $B$, and so on. 

This greedy pairing strategy balances the sums. If a valid constant sum $K$ exists for all pairs after sorting $A$ ascending and $B$ descending, then:
1. $A_i + B_i$ will be equal to $K$ (where $K = A_0 + B_0$) for every index $i$.
2. If any $A_i + B_i \neq K$, then it is impossible to form a uniform array $C$, and we output `-1`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N \log N)$ per test case, dominated by the sorting steps for arrays $A$ and $B$. The linear scans take $\mathcal{O}(N)$ time.
- **Space Complexity**: $\mathcal{O}(N)$ to store the elements of arrays $A$ and $B$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
    }

    // To make all elements of C equal to a constant K, we should pair the 
    // smallest elements of A with the largest elements of B, or vice-versa.
    // Specifically, if we sort A in ascending order and B in descending order,
    // then A[i] + B[i] must be constant for all i.
    sort(a.begin(), a.end());
    sort(b.rbegin(), b.rend());

    int target = a[0] + b[0];
    for (int i = 0; i < n; ++i) {
        if (a[i] + b[i] != target) {
            cout << -1 << "\n";
            return;
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";

    for (int i = 0; i < n; ++i) {
        cout << b[i] << (i == n - 1 ? "" : " ");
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