# [Shopping 2 (SHOPS2)](https://www.codechef.com/problems/SHOPS2)

- **Difficulty Rating**: 798
- **Solved in**: 1 attempt(s)

---

## Problem Summary

You are given $N$ items to purchase. There are two shops available, and for each item $i$, you are given:
- $A_i$: The price of the $i$-th item at Shop 1.
- $B_i$: The price of the $i$-th item at Shop 2.

Additionally, visiting a shop incurs a delivery fee of $D$, regardless of how many items you buy from that shop. This means:
- If you buy any items from Shop 1, you pay a one-time fee of $D$ plus the sum of prices of those items.
- If you buy any items from Shop 2, you pay a one-time fee of $D$ plus the sum of prices of those items.
- If you buy items from **both** shops, you must pay the delivery fee $D$ twice (once for each shop).

The goal is to find the minimum total cost to buy all $N$ items.

---

## Intuition & Mathematical Observation

To find the minimum cost to buy all items, we can categorize our purchasing strategies into three mutually exclusive scenarios:

1. **Buy everything from Shop 1**: 
   - We visit only Shop 1, paying the delivery fee $D$ once.
   - Total Cost = $D + \sum_{i=1}^{N} A_i$.

2. **Buy everything from Shop 2**: 
   - We visit only Shop 2, paying the delivery fee $D$ once.
   - Total Cost = $D + \sum_{i=1}^{N} B_i$.

3. **Buy each item from the cheaper individual shop**: 
   - For each item $i$, we compare its price at Shop 1 ($A_i$) and Shop 2 ($B_i$) and pick the minimum $\min(A_i, B_i)$. 
   - Since we might potentially purchase items from both shops, we must account for paying the delivery fee $D$ twice (once for Shop 1 if we buy at least one item there, and once for Shop 2).
   - Total Cost = $2 \times D + \sum_{i=1}^{N} \min(A_i, B_i)$. *(Note: Even if all optimal items happen to fall into one shop, paying the extra $D$ in this formula is safe because the problem allows us to compare it against Options 1 and 2).*

The final answer will simply be the minimum of these three calculated costs.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case. We iterate through the arrays of size $N$ a constant number of times to compute the sums and minimums.
- **Space Complexity**: $\mathcal{O}(N)$ to store the prices of the items in vectors $A$ and $B$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int N;
    long long D;
    cin >> N >> D;
    
    vector<long long> A(N), B(N);
    long long sumA = 0, sumB = 0;
    
    for (int i = 0; i < N; i++) {
        cin >> A[i];
        sumA += A[i];
    }
    
    for (int i = 0; i < N; i++) {
        cin >> B[i];
        sumB += B[i];
    }
    
    // Option 1: Buy all items from Shop 1
    long long cost1 = D + sumA;
    
    // Option 2: Buy all items from Shop 2
    long long cost2 = D + sumB;
    
    // Option 3: Buy each item from the cheaper of the two shops
    long long cost3 = 2 * D;
    for (int i = 0; i < N; i++) {
        cost3 += min(A[i], B[i]);
    }
    
    // The minimum cost among all valid strategies
    long long ans = min({cost1, cost2, cost3});
    cout << ans << "\n";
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