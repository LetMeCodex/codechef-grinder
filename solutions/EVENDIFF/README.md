# [Even Differences (EVENDIFF)](https://www.codechef.com/problems/EVENDIFF)

- **Difficulty Rating**: -1
- **Solved in**: 1 attempt(s)

## Problem Summary
Given an array $A$ of $N$ integers, we want to make the difference between **every** pair of elements in the array an **even number**. To achieve this, we can change any element in the array to any other integer in one operation. We need to find the minimum number of operations required.

---

## Intuition & Mathematical Observation

To determine when the difference between two numbers is even, we can look at their parities (even or odd):
- $\text{Even} - \text{Even} = \text{Even}$
- $\text{Odd} - \text{Odd} = \text{Even}$
- $\text{Even} - \text{Odd} = \text{Odd}$
- $\text{Odd} - \text{Even} = \text{Odd}$

For *all* pairwise differences in the array to be even, **all elements in the array must have the same parity**. That is, either:
1. All elements are **even**, OR
2. All elements are **odd**.

To minimize the number of operations (changes), we should count how many even numbers and how many odd numbers are initially in the array. 
- If we decide to make all numbers **even**, we need to change all the **odd** numbers. The cost would be `odd_count`.
- If we decide to make all numbers **odd**, we need to change all the **even** numbers. The cost would be `even_count`.

Thus, the minimum operations required is $\min(\text{even\_count}, \text{odd\_count})$.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, as we iterate through the array of size $N$ once to count the even and odd numbers.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, since we only use a few variables to store counts.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    int even_count = 0;
    int odd_count = 0;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        if (a % 2 == 0) {
            even_count++;
        } else {
            odd_count++;
        }
    }
    // All pairwise differences are even if and only if 
    // either all numbers are even or all numbers are odd.
    // To minimize operations, we should change the minority parity to match the majority parity.
    cout << min(even_count, odd_count) << "\n";
}

int main() {
    // Optimize standard I/O operations for competitive programming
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