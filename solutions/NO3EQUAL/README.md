# [No 3 Equal (NO3EQUAL)](https://www.codechef.com/problems/NO3EQUAL)

- **Difficulty Rating**: 1064
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given a string $s$ of length $n$ consisting of characters. Our objective is to find the minimum number of character replacements (edits) required to ensure that no three consecutive characters in the string are equal (i.e., we cannot have `AAA`, `BBB`, etc., as substrings).

---

## Intuition & Mathematical Observation
To eliminate sequences of three or more identical consecutive characters, we should look at the string as a collection of contiguous identical blocks of characters (runs). 

For example, if we have a block of identical characters of length `len`, the maximum number of consecutive identical characters allowed is `2`. Every time we encounter a block of length $L \ge 3$, we can break the sequence of three identical characters by changing one character in the middle of every group of $3$. 

Specifically:
- A block of length $1$ or $2$ requires $0$ edits (e.g., `A`, `AA`).
- A block of length $3$ requires $1$ edit (e.g., `AAA` $\rightarrow$ `A A X`).
- A block of length $4$ requires $1$ edit (e.g., `AAAA` $\rightarrow$ `AA X A`).
- A block of length $5$ requires $1$ edit (e.g., `AAAAA` $\rightarrow$ `AA X AA`).
- A block of length $6$ requires $2$ edits, and so on.

Thus, for any contiguous block of identical characters of length `len`, the minimum number of edits required to fix that block is given by integer division: $\lfloor \frac{\text{len}}{3} \rfloor$. We simply sum this value over all contiguous blocks in the string.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(n)$ per test case, where $n$ is the length of the string. We iterate through the string a constant number of times using a two-pointer approach to find the lengths of all identical blocks.
- **Space Complexity**: $\mathcal{O}(n)$ to store the input string $s$.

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

    int edits = 0;
    int i = 0;
    while (i < n) {
        int j = i;
        // Find the length of the contiguous block of identical characters
        while (j < n && s[j] == s[i]) {
            j++;
        }
        int len = j - i;
        // Each block of 3 identical characters requires 1 edit
        edits += len / 3;
        i = j;
    }

    cout << edits << "\n";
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