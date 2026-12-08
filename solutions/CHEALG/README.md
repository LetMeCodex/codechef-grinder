# [Check Algorithm (CHEALG)](https://www.codechef.com/problems/CHEALG)

- **Difficulty Rating**: 1273
- **Solved in**: 1 attempt(s)

---

## Problem Summary
The problem requires us to determine whether a given string $S$ can be made "shorter" using a simple run-length encoding (RLE) compression scheme. 

In this compression scheme, consecutive identical characters are replaced by the character itself followed by the number of times it repeats consecutively. For example, the string `aaabbcccc` would be represented as `a3b2c4`. 

We need to calculate the length of this compressed representation. If the length of the compressed string is strictly less than the original string's length, we output `YES`; otherwise, we output `NO`.

---

## Intuition & Mathematical Observation
1. **Run-Length Encoding (RLE):** We can iterate through the string and group consecutive identical characters. 
2. **Length Calculation:** For each group consisting of a character $c$ and its frequency $count$:
   - The character itself contributes $1$ to the compressed length.
   - The frequency count contributes the number of digits required to write the integer $count$ (e.g., $count = 12$ takes $2$ characters, $count = 5$ takes $1$ character).
3. **Comparison:** After iterating through the entire string and summing up the lengths of all compressed segments, we compare this `compressed_len` with the original string length $n$. 
   - If `compressed_len < n`, the compression is successful and efficient, so we print `YES`.
   - Otherwise, we print `NO`.

---

## Complexity Analysis

- **Time Complexity:** $\mathcal{O}(N)$ where $N$ is the length of the string $S$. We iterate through the string characters a constant number of times using two pointers (or a `while` loop within a `while` loop), performing $\mathcal{O}(1)$ operations for each character.
- **Space Complexity:** $\mathcal{O}(1)$ auxiliary space, as we only use a few integer variables (`compressed_len`, `count`, `i`, `temp`) and the string $S$ itself.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s;
    cin >> s;
    
    int n = s.length();
    int compressed_len = 0;
    
    int i = 0;
    while (i < n) {
        char c = s[i];
        int count = 0;
        while (i < n && s[i] == c) {
            count++;
            i++;
        }
        
        // Character takes 1 space, count takes digits of count
        compressed_len += 1;
        int temp = count;
        while (temp > 0) {
            compressed_len++;
            temp /= 10;
        }
    }
    
    if (compressed_len < n) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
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