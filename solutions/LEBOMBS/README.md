# [Little Elephant and Bombs (LEBOMBS)](https://www.codechef.com/problems/LEBOMBS)

- **Difficulty Rating**: 1284
- **Solved in**: 1 attempt(s)

## Problem Summary
We are given a string representing a row of buildings, where each building is either safe (`0`) or has a bomb (`1`). When a bomb detonates at position $i$, it destroys:
1. The building itself ($i$)
2. The building to its left ($i - 1$, if it exists)
3. The building to its right ($i + 1$, if it exists)

Our task is to find the total number of buildings that remain **safe** (i.e., not destroyed by any bomb) after all bombs have detonated.

---

## Intuition & Mathematical Observation
Since the destruction rules are strictly local (affecting only a building and its immediate neighbors), we can simulate the process directly:
1. We can maintain a boolean tracking array (`destroyed`) of size $n$, initialized to `false`.
2. We iterate through the string of buildings. Whenever we encounter a bomb (`'1'` at index $i$), we mark the current building $i$, the left neighbor $i - 1$ (if $i > 0$), and the right neighbor $i + 1$ (if $i < n - 1$) as destroyed.
3. After checking all buildings, we simply count how many buildings remain `false` in our `destroyed` array and output that count.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, where $N$ is the number of buildings. We iterate through the string twice: once to mark destroyed buildings and once to count the safe ones.
- **Space Complexity**: $\mathcal{O}(N)$ to store the input string and the `destroyed` boolean vector of size $N$.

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

    vector<bool> destroyed(n, false);

    for (int i = 0; i < n; ++i) {
        if (s[i] == '1') {
            destroyed[i] = true;
            if (i > 0) {
                destroyed[i - 1] = true;
            }
            if (i < n - 1) {
                destroyed[i + 1] = true;
            }
        }
    }

    int safe_count = 0;
    for (int i = 0; i < n; ++i) {
        if (!destroyed[i]) {
            safe_count++;
        }
    }

    cout << safe_count << "\n";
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