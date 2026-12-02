# [Comfortable Seating (CYCYC)](https://www.codechef.com/problems/CYCYC)
- **Difficulty Rating**: 874
- **Solved in**: 2 attempt(s)

## Problem Summary
The problem asks us to determine whether a given array (representing seating capacities or values) satisfies a specific condition. Specifically, we need to check if the minimum value in the array appears at least twice. If it does, we output `"YES"`; otherwise, we output `"NO"`.

---

## Intuition & Mathematical Observation
1. **Find the Minimum**: We first need to find the smallest element present in the array.
2. **Frequency Check**: We then count how many times this minimum value appears. 
3. **Condition**: If the frequency of the minimum element is greater than or equal to $2$, the condition is met and we print `"YES"`. Otherwise, we print `"NO"`.

---

## Complexity Analysis
- **Time Complexity**: $\mathcal{O}(N)$ per test case, where $N$ is the number of elements in the array. We iterate through the array once to find both the minimum value and its frequency.
- **Space Complexity**: $\mathcal{O}(N)$ to store the array elements (or $\mathcal{O}(1)$ auxiliary space if we processed the elements on the fly without storing them in a vector).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    int min_val = 1e9;
    int min_count = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] < min_val) {
            min_val = a[i];
            min_count = 1;
        } else if (a[i] == min_val) {
            min_count++;
        }
    }

    if (min_count >= 2) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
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