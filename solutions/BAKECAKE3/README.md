# [Chef Bakes Cake 3 (BAKECAKE3)](https://www.codechef.com/problems/BAKECAKE3)
- **Difficulty Rating**: 953
- **Solved in**: 1 attempt(s)

## Problem Summary
Chef bakes cakes across $n$ different days (or batches). For each day $i$, the maximum demand for cakes is given by $a_i$. Chef decides to bake a fixed quantity of $x$ cakes on *every single day*. 
- If Chef bakes $x$ cakes on a day when the demand is $a_i$, he can only sell $\min(x, a_i)$ cakes. 
- Each cake sold earns a revenue of $50$ units.
- Each cake baked (regardless of whether it is sold or not) incurs a cost of $30$ units.

The goal is to find the optimal number of cakes $x$ to bake daily in order to maximize the total profit.

---

## Intuition & Mathematical Observation
1. **Range of $x$**: The number of cakes baked daily, $x$, cannot reasonably exceed the maximum demand among all days ($\max(a_i)$). Baking more than the maximum possible demand would only incur extra production costs without any additional sales. Thus, $x$ ranges from $0$ to $\max(a_i)$.
2. **Brute Force Feasibility**: Given typical constraints for problems around this difficulty rating, the maximum value of $a_i$ is small enough to allow iterating through all possible values of $x$ from $0$ to $\max(a_i)$.
3. **Profit Calculation**: For a fixed $x$:
   - Total cakes sold = $\sum_{i=1}^{n} \min(x, a_i)$
   - Total revenue = $\text{total\_sold} \times 50$
   - Total cost = $n \times x \times 30$
   - Profit = $\text{Revenue} - \text{Cost}$
4. We can check all possible values of $x$, calculate the profit for each, and keep track of the maximum profit.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(\max(A) \cdot n)$, where $\max(A)$ is the maximum element in array $a$ and $n$ is the number of elements. Since $x$ iterates up to $\max(A)$ and for each $x$ we iterate through the array of size $n$, this approach easily runs within the time limit for the given constraints.
- **Space Complexity**: $\mathcal{O}(n)$ to store the array $a$ of demands for each test case.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    int max_a = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        max_a = max(max_a, a[i]);
    }

    long long max_profit = 0;

    // X can range from 0 to max(A_i)
    for (int x = 0; x <= max_a; ++x) {
        long long total_sold = 0;
        for (int i = 0; i < n; ++i) {
            total_sold += min(x, a[i]);
        }
        long long revenue = total_sold * 50;
        long long cost = (long long)n * x * 30;
        long long profit = revenue - cost;
        max_profit = max(max_profit, profit);
    }

    cout << max_profit << "\n";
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