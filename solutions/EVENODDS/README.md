# [Even the Odds (EVENODDS)](https://www.codechef.com/problems/EVENODDS)

- **Difficulty Rating**: 866
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given an array $A$ of size $N$. We need to find the length of the longest contiguous subsegment of $A$ (which may be the entire array) such that the total number of odd elements in that subsegment is even. 

---

## Intuition & Mathematical Observation
1. **Total Odd Elements is Already Even**: 
   If the count of odd numbers in the *entire* array is even, the whole array satisfies the condition. The maximum length is simply $N$.

2. **Total Odd Elements is Odd**: 
   If the total count of odd numbers is odd, the entire array cannot be used because its odd element count is not even. To make the odd count even, we must remove an odd number of odd elements from the subsegment. Since each element removal must come from either the prefix or the suffix of the array (to maintain a contiguous subsegment), we have two choices:
   - Remove everything from the beginning up to the **first odd element** (inclusive). This removes exactly $1$ odd number, leaving an even count of odd numbers in the remaining suffix. The length of this remaining suffix is $N - \text{first\_odd} - 1$.
   - Remove everything from the **last odd element** to the end (inclusive). This also removes $1$ odd number, leaving an even count of odd numbers in the remaining prefix. The length of this remaining prefix is $\text{last\_odd}$ (since indices are 0-based).

   To maximize the length of the subsegment, we take the maximum of these two possibilities: $\max(N - 1 - \text{first\_odd}, \text{last\_odd})$.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, as we iterate through the array a constant number of times to count the odd numbers and locate the first and last odd elements.
- **Space Complexity**: $\mathcal{O}(N)$ to store the array elements (which can also be optimized to $\mathcal{O}(1)$ by processing on the fly, but $\mathcal{O}(N)$ is well within the memory limits).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    int total_odd = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] % 2 != 0) {
            total_odd++;
        }
    }

    // If the total number of odd integers is even, the whole array is balanced.
    if (total_odd % 2 == 0) {
        cout << n << "\n";
        return;
    }

    // If the total number of odd integers is odd, we can remove either
    // all elements up to the first odd number (inclusive) OR
    // all elements from the last odd number to the end (inclusive).
    // The maximum length will be max(N - first_odd_index - 1, last_odd_index).
    int first_odd = -1, last_odd = -1;
    for (int i = 0; i < n; i++) {
        if (a[i] % 2 != 0) {
            if (first_odd == -1) {
                first_odd = i;
            }
            last_odd = i;
        }
    }

    int ans = max(n - 1 - first_odd, last_odd);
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