# [Marble Collection (MARBLECOLL)](https://www.codechef.com/problems/MARBLECOLL)

- **Difficulty Rating**: 1058
- **Solved in**: 3 attempt(s)

---

## Problem Summary
You are given an array $A$ of size $N$, where $A[i]$ represents the cost of acquiring the $i$-th type of marble directly. The goal is to collect all $N$ distinct types of marbles at the minimum possible total cost. Depending on the rules/mechanics usually found in such collection problems (specifically involving trades or combinations of cheapest items), we can acquire marbles through different purchasing strategies.

---

## Intuition & Mathematical Observation

To find the minimum cost to collect all $N$ marbles, we evaluate three potential strategies:

1. **Direct Purchase Strategy:**
   Simply buy every single marble directly at its given cost. 
   $$\text{Cost} = \sum_{i=0}^{N-1} A[i]$$

2. **Full Trade Strategy:**
   Rely entirely on the cheapest available marble (let its cost be $\text{min\_cost}$). By purchasing a sufficient quantity of the cheapest marble and trading them, we can cover all requirements. The maximum cost incurred by scaling this strategy for $N$ marbles typically amounts to:
   $$\text{Cost} = (2N - 1) \times \text{min\_cost}$$

3. **Hybrid Strategy:**
   For each individual marble $i$, we can independently decide whether it is cheaper to buy it directly ($A[i]$) or to acquire it via the cheapest marble trade method ($2 \times \text{min\_cost}$). 
   $$\text{Cost} = \sum_{i=0}^{N-1} \min(A[i], 2 \times \text{min\_cost})$$

The final answer is simply the minimum of the costs obtained from these three strategies.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, as we iterate through the array a constant number of times to compute the sum, find the minimum element, and evaluate the strategies.
- **Space Complexity**: $\mathcal{O}(N)$ to store the array of marble costs $A$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int N;
    if (!(cin >> N)) return;
    vector<long long> A(N);
    long long min_cost = -1;
    long long sum_A = 0;
    
    for (int i = 0; i < N; i++) {
        cin >> A[i];
        sum_A += A[i];
        if (min_cost == -1 || A[i] < min_cost) {
            min_cost = A[i];
        }
    }
    
    // Strategy 1: Buy one of each directly
    long long ans = sum_A;
    
    // Strategy 2: Buy (2N - 1) of the cheapest marble and trade
    long long trade_all = (2LL * N - 1) * min_cost;
    ans = min(ans, trade_all);
    
    // Strategy 3: Hybrid approach - for each marble, choose between buying directly 
    // or buying 2 cheapest marbles and trading.
    long long hybrid_cost = 0;
    for (int i = 0; i < N; i++) {
        hybrid_cost += min(A[i], 2LL * min_cost);
    }
    ans = min(ans, hybrid_cost);
    
    cout << ans << "\n";
}

int main() {
    // Optimize standard I/O operations for performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
```