# [Take it Easy (TIES)](https://www.codechef.com/problems/TIES)

- **Difficulty Rating**: 1289
- **Solved in**: 1 attempt(s)

---

## Problem Summary

We are given $n$ piles of candies, where the $i$-th pile has $a_i$ candies. In one operation, we can choose two piles, subtract $2^k$ ($k \ge 1$, so $2^k$ is always an even integer $\ge 2$) candies from one pile, and add the exact same number of candies ($2^k$) to another pile. 

We need to determine if it is possible to make the number of candies in all piles equal using any number of such operations.

---

## Intuition & Mathematical Observation

1. **Total Sum Condition:**
   For all piles to end up with an equal number of candies, the total sum of candies must be divisible by $n$. If `sum % n != 0`, it is impossible to distribute the candies equally, and we can immediately output `No`.
   
   If it is possible, every pile must end up with a target value equal to:
   $$\text{target} = \frac{\text{sum}}{n}$$

2. **Parity Preservation (The Key Insight):**
   The operation allows us to add or subtract an **even number** ($2^k$, where $k \ge 1$) from a pile. 
   - Adding or subtracting an even number preserves the parity (even/odd nature) of the number of candies in a pile.
   - Therefore, for any pile $i$ to reach the `target`, the difference $|a_i - \text{target}|$ must be an **even number**. If any pile has an odd difference from the `target`, it's impossible to bridge the gap using only even increments/decrements.

3. **Sufficiency:**
   Since any even difference can be expressed as a sum of powers of 2 (using its binary representation) and we can freely transfer candies between any pairs of piles, having all differences be even (along with the total sum being divisible by $n$) is both a necessary and sufficient condition.

---

## Complexity Analysis

- **Time Complexity:** 
  - Reading the input and calculating the sum takes $\mathcal{O}(n)$ time.
  - Checking the parity condition for each pile takes $\mathcal{O}(n)$ time.
  - Overall time complexity per test case is **$\mathcal{O}(n)$**, which easily runs well within the time limit for multiple test cases.

- **Space Complexity:** 
  - We store the pile sizes in a vector of size $n$.
  - Overall space complexity is **$\mathcal{O}(n)$**.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
    }

    // If the total sum cannot be divided equally among n piles, it's impossible.
    if (sum % n != 0) {
        cout << "No\n";
        return;
    }

    long long target = sum / n;

    // The operations only allow adding/subtracting 2^k (which are always even numbers for k >= 1).
    // Thus, the difference between any pile's initial candies and the target must be even 
    // to preserve parity.
    for (int i = 0; i < n; i++) {
        if (abs(a[i] - target) % 2 != 0) {
            cout << "No\n";
            return;
        }
    }

    cout << "Yes\n";
}

int main() {
    // Optimize standard input/output streams for performance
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