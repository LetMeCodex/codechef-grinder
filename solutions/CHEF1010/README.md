# [Chef Loves 1010 (CHEF1010)](https://www.codechef.com/problems/CHEF1010)

- **Difficulty Rating**: 1335
- **Solved in**: 1 attempt(s)

---

## Problem Summary
Given a binary string $S$ of length $N$, Chef can reorder its characters in any way he wants. He wants to maximize the number of (potentially overlapping) continuous occurrences of the substring `"1010"` in the resulting string. We need to find this maximum possible count.

---

## Intuition & Mathematical Observation
1. **Requirements for `"1010"`**: 
   - Each `"1010"` substring consists of two `'1'`s and two `'0'`s.
   - When we string together alternating characters to maximize the overlapping occurrences of `"1010"`, the maximum number of times `"1010"` can appear as a substring is strictly constrained by the total count of `'0'`s ($C_0$) and `'1'`s ($C_1$) available in the string.
2. **Deriving the Formula**:
   - To form alternating patterns, we are bottlenecked by the count of the minority character, $\min(C_0, C_1)$.
   - Due to the overlapping nature and structural constraints of the pattern `"1010"`, the maximum number of occurrences we can form is given by $\max(0, \min(C_0, C_1) - 1)$.
   - If $\min(C_0, C_1) < 2$, we don't have enough characters to even form a single `"1010"`, yielding an answer of `0`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, where $N$ is the length of the string $S$. We iterate through the string once to count the occurrences of `'0'` and `'1'`.
- **Space Complexity**: $\mathcal{O}(N)$ to store the input string $S$ (or $\mathcal{O}(1)$ auxiliary space).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    int count0 = 0, count1 = 0;
    for (char c : s) {
        if (c == '0') count0++;
        else count1++;
    }

    // The maximum number of overlapping "1010" substrings 
    // we can form is limited by the minimum count of zeros and ones minus one.
    int ans = max(0, min(count0, count1) - 1);
    cout << ans << "\n";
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