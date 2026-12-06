# [Faded Palindromes (LEXOPAL)](https://www.codechef.com/problems/LEXOPAL)
- **Difficulty Rating**: 1335
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given a string `s` consisting of lowercase English letters and the '.' character (which represents a "faded" or missing character). We need to replace all the '.' characters such that:
1. The resulting string is a **palindrome**.
2. The resulting string is **lexicographically smallest** possible.

If it is impossible to form a palindrome, we should output `-1`.

---

## Intuition & Mathematical Observation

A palindrome reads the same forwards and backwards. This means that for any character at index `i`, it must be equal to the character at its symmetric opposite index, `n - 1 - i`. 

To process this efficiently, we can use a two-pointer approach:
- One pointer `l` starting from the beginning of the string ($0$).
- Another pointer `r` starting from the end of the string ($n - 1$).

We move both pointers inward (`l++` and `r--`) until they meet in the middle (`l > r`). At each step, we compare `s[l]` and `s[r]`:
1. **Both are '.'**: To make the string lexicographically smallest, we should replace both with the smallest English letter, which is `'a'`.
2. **One is '.' and the other is a character**: The '.' must be replaced by the existing character to satisfy the palindrome condition.
3. **Both are characters and they are equal**: No changes are needed, and we simply move inward.
4. **Both are characters and they are NOT equal**: It is impossible to make a palindrome, so we set a flag to false and terminate early (outputting `-1`).

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(|S|)$ per test case, where $|S|$ is the length of the string. We iterate through the string at most once using the two pointers.
- **Space Complexity**: $\mathcal{O}(|S|)$ to store and modify the string in memory.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s;
    cin >> s;
    int n = s.length();
    int l = 0, r = n - 1;
    bool possible = true;

    while (l <= r) {
        if (s[l] == '.' && s[r] == '.') {
            s[l] = 'a';
            s[r] = 'a';
        } else if (s[l] == '.') {
            s[l] = s[r];
        } else if (s[r] == '.') {
            s[r] = s[l];
        } else if (s[l] != s[r]) {
            possible = false;
            break;
        }
        l++;
        r--;
    }

    if (possible) {
        cout << s << "\n";
    } else {
        cout << -1 << "\n";
    }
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