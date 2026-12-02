# [Chef and Fixed Deposits (MINFD)](https://www.codechef.com/problems/MINFD)

- **Difficulty Rating**: 1271
- **Solved in**: 1 attempt(s)

---

## Problem Summary
Chef has $N$ fixed deposits, where the value of the $i$-th fixed deposit is given by $A_i$. He wants to withdraw a total amount of at least $X$ by opening the minimum possible number of fixed deposits. 

Find the minimum number of fixed deposits required to reach a sum of at least $X$. If it is impossible to accumulate at least $X$ even by withdrawing all the fixed deposits, output `-1`.

---

## Intuition & Mathematical Observation
To minimize the number of fixed deposits needed to reach a target sum $X$, we should always choose the fixed deposits with the largest possible values first. 

1. **Feasibility Check**: First, calculate the total sum of all fixed deposits. If the total sum is less than $X$, it's impossible to reach the target, so we immediately output `-1`.
2. **Greedy Approach**: If the total sum is at least $X$, we sort the fixed deposits in **descending order** (largest to smallest). By iterating through the sorted array and accumulating the sums one by one, we guarantee that we reach the target sum $X$ using the fewest fixed deposits possible.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N \log N)$ per test case, dominated by the sorting step of the array of size $N$.
- **Space Complexity**: $\mathcal{O}(N)$ to store the fixed deposit amounts in a vector.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    long long x;
    cin >> n >> x;
    
    vector<long long> a(n);
    long long total = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        total += a[i];
    }
    
    // If the sum of all fixed deposits is less than x, it's impossible.
    if (total < x) {
        cout << -1 << "\n";
        return;
    }
    
    // Sort in descending order to pick the largest FDs first
    sort(a.rbegin(), a.rend());
    
    long long current_sum = 0;
    int count = 0;
    for (int i = 0; i < n; i++) {
        current_sum += a[i];
        count++;
        if (current_sum >= x) {
            cout << count << "\n";
            return;
        }
    }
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