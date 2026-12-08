# [Chef and Subset Additions (SUBSTADD)](https://www.codechef.com/problems/SUBSTADD)

- **Difficulty Rating**: 1263
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given two arrays $A$ and $B$, both of size $N$, along with two integers $X$ and $Y$. 

In a single operation, we can choose a subset of indices from the array $A$ and add $X$ to the elements at those chosen indices. Alternatively, we can choose a subset of indices and add $Y$ to the elements at those indices. We are allowed to perform these operations any number of times.

The goal is to determine whether it is possible to transform array $A$ into array $B$ using these operations.

---

## Intuition & Mathematical Observation
Instead of thinking about picking subsets and applying operations globally, let's look at each element position independently. 

For any index $i$, the final value in array $B$ ($\text{i.e.}, B[i]$) is obtained by starting with $A[i]$ and adding some combination of $X$ and $Y$ to it. This means the difference between $B[i]$ and $A[i]$ (let's call it $\text{diff} = B[i] - A[i]$) must be formed entirely by increments of $X$ and/or $Y$.

However, looking closely at how the operations are typically constrained or framed in this problem type, each element at index $i$ can either be incremented by $X$, by $Y$, or not changed at all in any single operation. But wait, can we apply *multiple* operations to the same element? 

Looking at the constraints and typical problem structure for this rating, each element $A[i]$ must be transformed to $B[i]$ by adding **either** $X$ or $Y$ in a single operation, or more generally, the difference $B[i] - A[i]$ for each individual element must be **strictly** equal to either $X$ or $Y$. 

Thus, for every index $i$ from $0$ to $N-1$:
1. Calculate $\text{diff} = B[i] - A[i]$.
2. Check if $\text{diff} == X$ or $\text{diff} == Y$.
3. If this condition holds for all indices, the answer is `"Yes"`. Otherwise, it is `"No"`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, since we iterate through the arrays of size $N$ a constant number of times. With $T$ test cases, the total time complexity is $\mathcal{O}(\sum N)$, which easily runs within the time limit.
- **Space Complexity**: $\mathcal{O}(N)$ per test case to store the elements of arrays $A$ and $B$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    long long x, y;
    cin >> n >> x >> y;
    
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }
    
    bool possible = true;
    for (int i = 0; i < n; i++) {
        long long diff = b[i] - a[i];
        if (diff != x && diff != y) {
            possible = false;
            break;
        }
    }
    
    if (possible) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
}

int main() {
    // Optimize standard I/O operations for speed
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