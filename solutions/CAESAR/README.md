# [Caesar Cipher (CAESAR)](https://www.codechef.com/problems/CAESAR)

- **Difficulty Rating**: 1232
- **Solved in**: 1 attempt(s)

---

## Problem Summary

We are given three strings of length $N$: $S$, $T$, and $U$, consisting of lowercase English letters. 
String $T$ is formed by applying a Caesar cipher with an unknown shift $K$ to string $S$. This means every character in $S$ is shifted forward by $K$ positions in the alphabet (wrapping around from 'z' to 'a' if necessary).

Our task is to find the resulting string when the same Caesar cipher (with the same shift $K$) is applied to string $U$.

---

## Intuition & Mathematical Observation

1. **Determine the Shift ($K$)**: 
   Since all characters in string $S$ are shifted by the exact same value $K$ to produce string $T$, we can determine $K$ by comparing the first characters of $S$ and $T$ (or any corresponding pair of characters).
   
   Converting characters to 0-indexed integer values (where `'a'` = $0$, `'b'` = $1$, $\dots$, `'z'` = $25$), the shift relation is:
   $$\text{shift}(S[i]) + K \equiv \text{shift}(T[i]) \pmod{26}$$

   Rearranging this gives the formula for $K$:
   $$K = (T[0] - S[0] + 26) \pmod{26}$$
   Adding $26$ before taking the modulo ensures that the result remains non-negative even if $T[0] < S[0]$.

2. **Apply the Cipher to $U$**:
   Once we have found $K$, we iterate through each character of string $U$ and apply the shift $K$ using modulo arithmetic:
   $$\text{shifted\_char} = \text{'a'} + (U[i] - \text{'a'} + K) \pmod{26}$$

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, where $N$ is the length of the strings. We iterate through the strings of length $N$ a constant number of times to compute $K$ and generate the result string. For $Q$ test cases, the total time complexity is $\mathcal{O}(Q \times N)$, which easily fits within the time limit.
- **Space Complexity**: $\mathcal{O}(N)$ per test case to store the strings $S$, $T$, $U$, and the resulting output string.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    string s, t, u;
    cin >> s >> t >> u;

    // Find the shift K from the first character of S and T
    // Since all characters are shifted by the same K, 
    // (s[0] - 'a' + K) % 26 = t[0] - 'a'
    // K = (t[0] - s[0] + 26) % 26
    int k = (t[0] - s[0] + 26) % 26;

    // Apply ROT-K to string U
    string result = "";
    for (int i = 0; i < n; i++) {
        char shifted = 'a' + (u[i] - 'a' + k) % 26;
        result += shifted;
    }

    cout << result << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    cin >> q;
    while (q--) {
        solve();
    }

    return 0;
}
```