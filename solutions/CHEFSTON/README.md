# [Chef and Stones (CHEFSTON)](https://www.codechef.com/problems/CHEFSTON)

- **Difficulty Rating**: 1327
- **Solved in**: 1 attempt(s)

---

## Problem Summary
Chef has $N$ types of stones. For each type $i$ (from $1$ to $N$):
- It takes $A_i$ seconds to collect one stone of type $i$.
- Each stone of type $i$ can be sold for $B_i$ profit.

Chef has a total of $K$ seconds available. He can choose **only one type** of stone to collect for the entire duration of $K$ seconds (he cannot mix and match different types of stones). 

The goal is to find the maximum possible profit Chef can earn within $K$ seconds.

---

## Intuition & Mathematical Observation
Since Chef can only choose a single type of stone $i$ to collect for all $K$ seconds:
1. The maximum number of stones of type $i$ that Chef can collect in $K$ seconds is given by integer division: $\lfloor \frac{K}{A_i} \rfloor$.
2. The profit obtained from collecting this maximum number of stones of type $i$ is: 
   $$\text{Profit}_i = \left\lfloor \frac{K}{A_i} \right\rfloor \times B_i$$
3. To maximize the overall profit, we can independently calculate the profit for each of the $N$ stone types and find the maximum among them.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per testcase. We iterate through the $N$ stone types once to compute the profit for each type and find the maximum.
- **Space Complexity**: $\mathcal{O}(N)$ per testcase to store the arrays $A$ and $B$. (This can even be optimized to $\mathcal{O}(1)$ auxiliary space by processing inputs on the fly, but $\mathcal{O}(N)$ easily fits within the memory limits).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    long long k;
    cin >> n >> k;
    
    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    
    vector<long long> b(n);
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }
    
    long long max_profit = 0;
    for (int i = 0; i < n; i++) {
        long long count = k / a[i];
        long long current_profit = count * b[i];
        if (current_profit > max_profit) {
            max_profit = current_profit;
        }
    }
    
    cout << max_profit << "\n";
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