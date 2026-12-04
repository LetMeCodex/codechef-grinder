# [Chef and his daily routine (CHEFROUT)](https://www.codechef.com/problems/CHEFROUT)

- **Difficulty Rating**: 1292
- **Solved in**: 1 attempt(s)

---

## Problem Summary
Chef has a strict daily routine represented by a string of activities:
- **C**: Cooking
- **E**: Eating
- **S**: Sleeping

The valid chronological order of these activities is always **Cooking (C)** $\rightarrow$ **Eating (E)** $\rightarrow$ **Sleeping (S)**. This means an activity cannot happen before an activity that logically precedes it in the routine. 

Given a string representing a sequence of activities performed on a day, we need to determine whether the sequence is valid according to Chef's routine. If the sequence is valid, output `"yes"`; otherwise, output `"no"`.

---

## Intuition & Mathematical Observation
The problem requires that the characters in the string appear in the non-decreasing order: **C $\rightarrow$ E $\rightarrow$ S**. 

If we look at the ASCII values of these characters:
- `'C'` = 67
- `'E'` = 69
- `'S'` = 83

Notice that their alphabetical and logical order matches their ASCII values (`'C' < 'E' < 'S'`). 

Because of this property, a sequence is valid if and only if every character in the string is greater than or equal to the character immediately preceding it. If we encounter any transition where `s[i] < s[i - 1]` (e.g., `'E'` before `'C'`, or `'S'` before `'E'`), the routine is invalid.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, where $N$ is the length of the string. We iterate through the string of length $N$ exactly once.
- **Space Complexity**: $\mathcal{O}(N)$ to store the input string (or $\mathcal{O}(1)$ auxiliary space if we disregard the input storage).

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s;
    cin >> s;
    
    // Order must be C -> E -> S
    // This means we cannot have 'E' appearing before 'C',
    // 'S' appearing before 'C', or 'S' appearing before 'E'.
    // Equivalently, as we iterate through the string, the characters must be
    // in non-decreasing order: 'C' <= 'E' <= 'S' ASCII-wise.
    // ASCII values: 'C' = 67, 'E' = 69, 'S' = 83.
    // So 'C' < 'E' < 'S', which naturally matches the required order!
    
    bool possible = true;
    for (size_t i = 1; i < s.length(); ++i) {
        if (s[i] < s[i - 1]) {
            possible = false;
            break;
        }
    }
    
    if (possible) {
        cout << "yes\n";
    } else {
        cout << "no\n";
    }
}

int main() {
    // Optimize standard I/O operations for performance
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