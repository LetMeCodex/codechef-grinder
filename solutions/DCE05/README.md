# [Odd (DCE05)](https://www.codechef.com/problems/DCE05)

- **Difficulty Rating**: -1
- **Solved in**: 1 attempt(s)

## Problem Summary
We are given an integer $N$ representing a line of people numbered from $1$ to $N$ standing in a queue. We perform an operation repeatedly: we remove all people at odd positions until only one person is left. We need to find the original number (position) of the last remaining person.

## Intuition & Mathematical Observation
Let's trace the elimination process for a few small values of $N$:
- For $N = 1$: Person `1` is left immediately.
- For $N = 2$: People at odd positions are removed (`1`), leaving person `2`.
- For $N = 3$: People at odd positions (`1`, `3`) are removed, leaving person `2`.
- For $N = 4$: Odd positions (`1`, `3`) are removed first, leaving `2` and `4`. In the next round, the new odd position (`2` relative to the remaining) is removed, leaving `4`.

Notice the pattern of the last remaining element for powers of 2:
- $N = 1 \rightarrow 1$ ($2^0$)
- $N = 2 \rightarrow 2$ ($2^1$)
- $N = 4 \rightarrow 4$ ($2^2$)
- $N = 8 \rightarrow 8$ ($2^3$)

When $N$ is not an exact power of 2, the process effectively reduces the problem size by rounding down to the largest power of 2 less than or equal to $N$. Thus, the answer is always the **largest power of 2 that is less than or equal to $N$**.

## Complexity Analysis
- **Time Complexity**: $\mathcal{O}(\log N)$ per test case, as we repeatedly multiply the answer by $2$ until it exceeds $N$. With $T$ test cases, the total time complexity is $\mathcal{O}(T \log N)$, which easily runs well within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, since we only use a few scalar variables.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long n;
    cin >> n;
    long long ans = 1;
    // Find the largest power of 2 less than or equal to n
    while (ans * 2 <= n) {
        ans *= 2;
    }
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