# [Chef and Proxy (PROXYC)](https://www.codechef.com/problems/PROXYC)

- **Difficulty Rating**: 1383
- **Solved in**: 1 attempt(s)

---

## Problem Summary
Chef needs an attendance of at least $75\%$ over a total of $D$ working days to pass the course. You are given a string $S$ of length $D$ consisting of `'P'` (Present) and `'A'` (Absent) representing Chef's attendance record. 

However, Chef can assign a proxy on certain days under specific conditions:
1. Chef must be absent (`'A'`) on that day.
2. Chef must have been physically present on at least one of the two days immediately preceding it.
3. Chef must be physically present on at least one of the two days immediately following it.
4. Proxies cannot be given on the first 2 days or the last 2 days of the semester (i.e., indices $0, 1, D-2, D-1$ in 0-based indexing) because the required neighbors do not exist.

We need to find the **minimum** number of proxies Chef must add to reach at least $75\%$ attendance. If it is impossible, output `-1`.

---

## Intuition & Mathematical Observation

1. **Calculating the Target Attendance**:
   - The required attendance is $\ge 75\%$. 
   - For $D$ days, the minimum number of present days required is $\lceil 0.75 \times D \rceil$. Using integer arithmetic without floating-point inaccuracies, this can be computed as:
     $$\text{required} = \lfloor \frac{75 \times D + 99}{100} \rfloor$$

2. **Initial Check**:
   - Count how many `'P'`s already exist in the string $S$. If this count is already $\ge \text{required}$, we need $0$ proxies.

3. **Greedy Proxy Assignment**:
   - We iterate through the middle days of the semester (from index $2$ to $D-3$).
   - For each day where $S[i] == \text{'A'}$, we check if proxies are allowed:
     - **Left Condition**: $S[i-1] == \text{'P'}$ or $S[i-2] == \text{'P'}$
     - **Right Condition**: $S[i+1] == \text{'P'}$ or $S[i+2] == \text{'P'}$
   - If both conditions are satisfied, we can convert this `'A'` to a proxy (we can temporarily mark it or count it) and increment our proxy counter.
   - We greedily add proxies from left to right until the total present days (original `'P'`s + proxies) meet or exceed the `required` threshold.

4. **Feasibility**:
   - If after checking all eligible days we still haven't reached the `required` attendance, it is impossible, so we output `-1`. Otherwise, output the total number of proxies added.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(D)$ per test case. We iterate through the string of length $D$ a constant number of times (once to count initial presence, and once to check proxy conditions).
- **Space Complexity**: $\mathcal{O}(D)$ to store the attendance string $S$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int D;
    cin >> D;
    string S;
    cin >> S;

    int current_present = 0;
    for (char c : S) {
        if (c == 'P') {
            current_present++;
        }
    }

    // Required attendance is at least 75%, which means ceil(0.75 * D)
    int required = (75 * D + 99) / 100;

    if (current_present >= required) {
        cout << 0 << "\n";
        return;
    }

    int proxies_needed = required - current_present;
    int proxies_added = 0;

    for (int i = 2; i <= D - 3; i++) {
        if (S[i] == 'A') {
            // Check if proxy is possible on day i (0-based index i means day i+1)
            // Condition: present on at least one of (i-1, i-2) AND at least one of (i+1, i+2)
            bool left_ok = (S[i - 1] == 'P' || S[i - 2] == 'P');
            bool right_ok = (S[i + 1] == 'P' || S[i + 2] == 'P');

            if (left_ok && right_ok) {
                S[i] = 'X'; // Mark as proxy
                proxies_added++;
                if (current_present + proxies_added >= required) {
                    cout << proxies_added << "\n";
                    return;
                }
            }
        }
    }

    if (current_present + proxies_added >= required) {
        cout << proxies_added << "\n";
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