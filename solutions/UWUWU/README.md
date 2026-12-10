# [Cute Substrings (UWUWU)](https://www.codechef.com/problems/UWUWU)

- **Difficulty Rating**: 942
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given a string $S$ of length $N$. A substring of $S$ is called "cute" if:
1. Its length is **odd**.
2. Characters at **odd positions** (1st, 3rd, 5th, etc., relative to the start of the substring) are either `'u'` or `'o'`.
3. Characters at **even positions** (2nd, 4th, 6th, etc., relative to the start of the substring) are strictly `'w'`.

The goal is to find the maximum length of any cute substring contained within $S$.

---

## Intuition & Mathematical Observation
The problem defines a specific alternating pattern for cute substrings:
- Index $0$ (relative): `'u'` or `'o'`
- Index $1$ (relative): `'w'`
- Index $2$ (relative): `'u'` or `'o'`
- Index $3$ (relative): `'w'`
- ...and so on.

Given the constraints typically found at this difficulty level where $N$ is small enough (or by checking all possibilities depending on the exact constraints), we can iterate over all possible starting and ending points $(i, j)$ of substrings. For each substring, we check if its length is odd and if every character matches the required alternating pattern. Finally, we keep track of the maximum length found among all valid cute substrings.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N^3)$ in the worst-case for the brute-force nested loops over all pairs $(i, j)$ and validating the substring of length up to $N$. Given the problem constraints for a 942-rated problem, this approach easily passes within the time limit.
- **Space Complexity**: $\mathcal{O}(N)$ to store the input string $S$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

bool isValidChar(char c, int pos) {
    // pos is 0-indexed: even pos corresponds to 1st, 3rd, etc. (odd index in 1-based)
    // odd pos corresponds to 2nd, 4th, etc. (even index in 1-based)
    if (pos % 2 == 0) {
        return (c == 'u' || c == 'o');
    } else {
        return (c == 'w');
    }
}

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    int max_len = 0;

    // Check all possible substrings
    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            int len = j - i + 1;
            // Cute strings must have odd length
            if (len % 2 == 1) {
                bool cute = true;
                for (int k = i; k <= j; ++k) {
                    if (!isValidChar(s[k], k - i)) {
                        cute = false;
                        break;
                    }
                }
                if (cute) {
                    max_len = max(max_len, len);
                }
            }
        }
    }

    cout << max_len << "\n";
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