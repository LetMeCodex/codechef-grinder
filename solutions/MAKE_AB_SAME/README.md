# [Make A-B Same (MAKE_AB_SAME)](https://www.codechef.com/problems/MAKE_AB_SAME)

- **Difficulty Rating**: 1335
- **Solved in**: 1 attempt(s)

---

## Problem Summary

We are given two binary arrays, $A$ and $B$, of length $N$ (where $N \ge 3$). We are allowed to perform the following operation any number of times:
1. Choose three indices $i, j, k$ such that $1 \le i < j < k \le N$ (1-indexed).
2. Update $A_j = A_i \mid A_j \mid A_k$ (bitwise OR).

Our goal is to determine whether we can transform array $A$ into array $B$ using this operation.

---

## Intuition & Mathematical Observation

1. **Monotonicity of Operations:**
   The operation sets $A_j$ to the bitwise OR of $A_i, A_j,$ and $A_k$. Since it uses the OR operation, **it can never change a `1` to a `0`**. It can only change a `0` to a `1` if at least one of the selected elements is `1`.
   - Therefore, if $A_i = 1$ and $B_i = 0$ for any index $i$, it is **impossible** to transform $A$ into $B$. We immediately output `NO`.

2. **Availability of `1`s:**
   - If array $A$ contains **no `1`s** initially (`ones_in_a == 0`), we cannot generate any `1`s since all elements are `0`. Thus, if $B$ contains any `1`, it is impossible.
   - If array $A$ contains **at least one `1`**, we can propagate that `1` to any valid middle position because $N \ge 3$ allows us to use overlapping triples to move the influence of `1`s across the array.

3. **Immutability of Endpoints:**
   - In 1-indexing, the operation modifies $A_j$ where $1 < j < N$. Translating this to 0-indexing, the index $j$ must satisfy $0 < j < N - 1$.
   - This means **the endpoints $A[0]$ and $A[N-1]$ can never be modified** by the operation.
   - Consequently, if $A[0] \neq B[0]$ or $A[N-1] \neq B[N-1]$, we cannot make them match, and the answer is `NO`.

If all these conditions are satisfied, we can successfully transform $A$ into $B$, and the answer is `YES`.

---

## Complexity Analysis

- **Time Complexity:** $\mathcal{O}(N)$ per test case, as we iterate through the arrays a constant number of times to check the conditions.
- **Space Complexity:** $\mathcal{O}(N)$ to store the arrays $A$ and $B$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    int ones_in_a = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] == 1) ones_in_a++;
    }
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    // 1. If A[i] == 1 and B[i] == 0, we can never change 1 to 0.
    for (int i = 0; i < n; i++) {
        if (a[i] > b[i]) {
            cout << "NO\n";
            return;
        }
    }

    // 2. If there are no 1s in A, we can never produce a 1 in B.
    if (ones_in_a == 0) {
        for (int i = 0; i < n; i++) {
            if (b[i] == 1) {
                cout << "NO\n";
                return;
            }
        }
        cout << "YES\n";
        return;
    }

    // 3. The endpoints A[0] and A[N-1] cannot be modified by the operation 
    // because j must be strictly between the endpoints (1 <= i < j < k <= N).
    if (a[0] != b[0] || a[n - 1] != b[n - 1]) {
        cout << "NO\n";
        return;
    }

    cout << "YES\n";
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