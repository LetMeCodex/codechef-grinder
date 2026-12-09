# [Museum Tickets (MUSEUMTICKET)](https://www.codechef.com/problems/MUSEUMTICKET)

- **Difficulty Rating**: -1
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given an array $A$ of size $N$, where $A[i]$ represents the price of a museum ticket on day $i$. A ticket bought on day $i$ can be used on day $i$ or any subsequent day ($j \ge i$). We need to visit the museum on each of the $N$ days (meaning we need $N$ tickets in total, one for each day), and our goal is to minimize the total cost.

---

## Intuition & Mathematical Observation
To cover all $N$ days, we need to secure a ticket for each day $i$ from $1$ to $N$. 
- For any given day $i$, we can either buy a ticket directly on day $i$ for a cost of $A[i]$, or we could have bought it in advance on some earlier day $j \le i$ when the ticket price was cheaper and saved it for day $i$.
- To minimize the cost for day $i$, we should always choose the cheapest ticket available up to that day. This corresponds to the minimum value among all days from $1$ to $i$, which is the **prefix minimum** ($\min_{1 \le j \le i} A[j]$).

Thus, the minimum total cost to obtain a valid ticket for all $N$ days is simply the sum of the prefix minimums of the array $A$. We can compute this efficiently in a single pass by maintaining a running minimum.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, since we iterate through the array of size $N$ exactly once while performing $\mathcal{O}(1)$ operations at each step.
- **Space Complexity**: $\mathcal{O}(N)$ to store the array elements (which can be optimized to $\mathcal{O}(1)$ by processing elements on the fly, though $\mathcal{O}(N)$ is well within the limits).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    
    // To visit the museum on each of the next N days, we need N tickets in total.
    // A ticket bought on day i can be used on day i or any later day.
    // This means if we buy tickets on day i, we can use them on day i, i+1, ..., n.
    // Essentially, to have enough tickets by day i (for all previous days + day i),
    // the minimum cost to maintain a valid suffix or prefix is often related to running minimums.
    // More simply, at day i, the best price we could have paid for any ticket up to day i 
    // is the minimum price seen so far: min_{1 <= j <= i} A[j].
    // 
    // Why does running minimum work?
    // At each day i, we need 1 ticket for day i. We can either buy it on day i (cost A[i]), 
    // or we could have bought it on some earlier day j < i and saved it (cost A[j]).
    // To minimize the cost for day i, we should pick the minimum A[j] for all j <= i.
    // Since we need one ticket for each of the N days, the total minimum cost is simply the sum of prefix minimums of A.
    
    long long total_cost = 0;
    long long current_min = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        current_min = min(current_min, a[i]);
        total_cost += current_min;
    }
    
    cout << total_cost << "\n";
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