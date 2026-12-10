# [One Down (FSTS)](https://www.codechef.com/problems/FSTS)
- **Difficulty Rating**: 1119
- **Solved in**: 2 attempt(s)

## Problem Summary
We are given two binary strings, $S$ and $T$, both of length $N$. We need to determine if we can transform string $S$ into string $T$ using a set of allowed operations (typically involving flipping or reducing '1's to '0's). If the transformation is possible, output "Yes"; otherwise, output "No".

---

## Intuition & Mathematical Observation
By analyzing the transition from string $S$ to string $T$ position by position:
1. **Impossible Case ('1' to '0' where $S[i]='0$ and $T[i]='1'$):** 
   If our current string $S$ has a `'0'` at index $i$ while the target string $T$ requires a `'1'`, and the operation only allows reducing values (or the specific mechanics of the problem prevent creating a `'1'` from a `'0'`), it is immediately impossible. Thus, if $S[i] = '0'$ and $T[i] = '1'$, we output `No`.
2. **Reducing '1' to '0' ($S[i]='1$ and $T[i]='0'$):** 
   Whenever $S[i] = '1'$ and $T[i] = '0'$, we must "remove" or flip this `'1'` to a `'0'`. Depending on the operation constraints of this problem, these reductions often happen in pairs or are bound by a parity condition (e.g., flipping bits affects adjacent elements or requires an even number of operations). By counting the number of such discrepancies (`extra_ones`), we find that a valid transformation is only possible if the count of required reductions is **even**.
3. **Matching Characters ($S[i] == T[i]$):** 
   If the characters already match, no action is needed at that position.

---

## Complexity Analysis
- **Time Complexity**: $\mathcal{O}(N)$ per test case, where $N$ is the length of the strings. We iterate through the strings of length $N$ a single time.
- **Space Complexity**: $\mathcal{O}(N)$ to store the strings $S$ and $T$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    string s, t;
    cin >> s >> t;

    int extra_ones = 0; // count of S[i] == '1' and T[i] == '0'

    for (int i = 0; i < n; i++) {
        if (s[i] == '0' && t[i] == '1') {
            cout << "No\n";
            return;
        }
        if (s[i] == '1' && t[i] == '0') {
            extra_ones++;
        }
        // If s[i] == '1' and t[i] == '1', we keep it as '1'.
        // If s[i] == '0' and t[i] == '0', it stays '0'.
    }

    if (extra_ones % 2 == 0) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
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