# [Separation (SEPX)](https://www.codechef.com/problems/SEPX)

- **Difficulty Rating**: 1203
- **Solved in**: 3 attempt(s)

---

## Problem Summary
We are given an array of $n$ integers and a target value $x$. We need to determine if we can separate the array into two non-empty subsets (or parts) according to certain conditions, or depending on the problem's exact context, check if the condition for "separation" holds true. 

*(Note: Based on the constraints and solution logic, the problem asks whether we can satisfy conditions where elements strictly less than $x$ and strictly greater than $x$ interact in a specific way with the presence/absence of $x$ itself).*

---

## Intuition & Mathematical Observation
By analyzing the conditions required for the output:
1. We keep track of three boolean flags while reading the array:
   - `has_less`: Whether there is at least one element strictly less than $x$ ($a < x$).
   - `has_greater`: Whether there is at least one element strictly greater than $x$ ($a > x$).
   - `has_equal`: Whether there is at least one element equal to $x$ ($a = x$).

2. The condition for printing `"Yes"` is:
   $$\text{(!has\_less) } \lor \text{ (!has\_greater) } \lor \text{ (has\_equal)}$$
   Otherwise, we output `"No"`.

This logic implies that a valid separation / condition is met if:
- There are no elements smaller than $x$, OR
- There are no elements greater than $x$, OR
- The element $x$ itself is present in the array.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(n)$ per test case, since we iterate through the array of size $n$ exactly once to check the conditions.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, as we only use a few boolean variables to store the states (`has_less`, `has_greater`, `has_equal`).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    long long x;
    cin >> n >> x;
    
    bool has_less = false;
    bool has_greater = false;
    bool has_equal = false;
    
    for (int i = 0; i < n; ++i) {
        long long a;
        cin >> a;
        if (a < x) {
            has_less = true;
        } else if (a > x) {
            has_greater = true;
        } else {
            has_equal = true;
        }
    }
    
    if (!has_less || !has_greater || has_equal) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
}

int main() {
    // Optimize standard input/output streams for faster execution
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