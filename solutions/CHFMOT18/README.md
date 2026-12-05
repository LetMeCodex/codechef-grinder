# [Chef and Demonetisation (CHFMOT18)](https://www.codechef.com/problems/CHFMOT18)

- **Difficulty Rating**: 1250
- **Solved in**: 1 attempt(s)

---

## Problem Summary
Chef needs to get an amount $S$ using the minimum number of coins. The available coin denominations are $1, 2, 3, \dots, N$. We need to find the minimum number of coins required to sum up to $S$.

---

## Intuition & Mathematical Observation
This is a variation of the change-making problem, but with a continuous range of coin denominations up to $N$. To minimize the number of coins, we should greedily use the largest possible denomination available (i.e., $N$).

1. **If $S$ is even**:
   - If $S \le N$, we can form the amount using a single coin of value $S$. Thus, the answer is `1`.
   - If $S > N$, we can use as many coins of value $N$ as possible ($\lfloor S / N \rfloor$). If there is a remainder, we need one more coin to cover it.

2. **If $S$ is odd**:
   - Since $N$ can be even or odd, handling the parity directly is easier by using a coin of value `1` first.
   - If we use one `1`-value coin, the remaining amount to be formed is $S - 1$, which is guaranteed to be **even**.
   - Now, we can apply the logic for even numbers on $S - 1$ using denominations up to $N$, and add `1` to the coin count to account for the initial `1`-value coin.
   - Special edge cases like $S = 1$ are handled directly.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per test case, as the solution uses basic arithmetic operations and conditional checks. For $T$ test cases, the total time complexity is $\mathcal{O}(T)$.
- **Space Complexity**: $\mathcal{O}(1)$ since only a few variables are used to store the inputs and the answer.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long S, N;
    cin >> S >> N;

    if (S == 1) {
        cout << 1 << "\n";
        return;
    }

    if (S % 2 == 0) {
        if (S <= N) {
            cout << 1 << "\n";
        } else {
            long long ans = S / N;
            if (S % N != 0) {
                ans += 1;
            }
            cout << ans << "\n";
        }
    } else {
        // S is odd
        // We use one coin of value 1, and the remaining amount is S - 1 (which is even)
        S -= 1;
        if (S == 0) {
            cout << 1 << "\n";
        } else if (S <= N) {
            cout << 2 << "\n";
        } else {
            long long ans = S / N;
            if (S % N != 0) {
                ans += 1;
            }
            cout << ans + 1 << "\n";
        }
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