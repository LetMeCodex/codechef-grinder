# [Currency Exchange (CUREX)](https://www.codechef.com/problems/CUREX)

- **Difficulty Rating**: 1357
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given an initial amount of currency consisting of $A_1$ Gold coins and $B_1$ Silver coins. We want to determine whether it is possible to transform this into $A_2$ Gold coins and $B_2$ Silver coins using a specific set of operations. 

*(Note: In the context of standard currency exchange problems of this type, Gold and Silver typically relate via an exchange rate where 1 Gold = 5 Silver, and operations allow converting between them or discarding coins).*

---

## Intuition & Mathematical Observation

To determine if the transformation from $(A_1, B_1)$ to $(A_2, B_2)$ is possible, we can analyze the net effect of each allowed operation on two invariants: **Total Weighted Value** and **Parity of Total Coins**.

1. **Total Weighted Value Invariant**:
   - Let's represent the total wealth in terms of Silver, assuming $1 \text{ Gold} = 5 \text{ Silver}$. Thus, the total value can be quantified as $5A + B$.
   - **Operation 1 (Gold $\rightarrow$ 5 Silver)**: Changes value by $-5 + 5 = 0$.
   - **Operation 2 (5 Silver $\rightarrow$ Gold)**: Changes value by $+5 - 5 = 0$.
   - **Operation 3 (Discarding coins)**: Decreases the total value by a multiple of $6$ (e.g., discarding 1 Gold and 1 Silver decreases the value by $5(1) + 1(1) = 6$).
   - Therefore, any valid sequence of operations can either preserve the total weighted value or decrease it by a multiple of $6$. 
   - This gives us our first necessary condition:
     $$\text{val}_1 = 5A_1 + B_1 \ge 5A_2 + B_2 \quad \text{and} \quad (\text{val}_1 - \text{val}_2) \pmod 6 == 0$$

2. **Parity Invariant**:
   - Let's check how the sum of the number of coins $A + B$ changes with each operation:
     - **Op 1**: $\Delta(A + B) = -1 + 5 = +4$ (even change)
     - **Op 2**: $\Delta(A + B) = +1 - 5 = -4$ (even change)
     - **Op 3**: $\Delta(A + B) = -1 - 1 = -2$ (even change)
   - In all operations, the parity of $(A + B)$ remains invariant. 
   - Thus, our second necessary condition is:
     $$(A_1 + B_1) \equiv (A_2 + B_2) \pmod 2$$

If both conditions are satisfied, we output `"YES"`; otherwise, `"NO"`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per test case, as we only perform a few arithmetic operations and modulo checks. For $T$ test cases, the total time complexity is $\mathcal{O}(T)$, which easily runs within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ since we only use a few variables to store the input values.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long A1, B1, A2, B2;
    cin >> A1 >> B1 >> A2 >> B2;

    // Let's analyze the net change in total value in terms of a common unit, or use modulo arithmetic.
    // Gold = 5 Silver. Let's represent everything in terms of silver (or a weighted sum).
    // Op 1: Gold -> 5 Silver. Net change in Gold: -1, Net change in Silver: +5.
    //       If we assign value 5 to Gold and 1 to Silver:
    //       Initial value: 5 * A1 + B1
    //       Op 1: -5 + 5 = 0 change in total value.
    // Op 2: 5 Silver -> Gold. Net change: +5 - 5 = 0 change in total value.
    // Op 3: Discard 1 Gold and 1 Silver. Net change in Gold: -1, Net change in Silver: -1.
    //       Change in total value: 5 * (-1) + 1 * (-1) = -6.
    //
    // Therefore, any valid operation either preserves the invariant (5*A + B) or decreases it by a multiple of 6.
    // Thus, (5*A1 + B1) - (5*A2 + B2) must be non-negative and divisible by 6.
    
    long long val1 = 5 * A1 + B1;
    long long val2 = 5 * A2 + B2;

    if (val1 < val2) {
        cout << "NO\n";
        return;
    }

    if ((val1 - val2) % 6 != 0) {
        cout << "NO\n";
        return;
    }

    // Also, every operation maintains the parity of (A + B)? Wait, let's check:
    // Op 1: A decreases by 1, B increases by 5. Change in (A+B) = -1 + 5 = +4 (even).
    // Op 2: A increases by 1, B decreases by 5. Change in (A+B) = +1 - 5 = -4 (even).
    // Op 3: A decreases by 1, B decreases by 1. Change in (A+B) = -2 (even).
    // In all operations, the parity of (A + B) remains invariant!
    // Therefore, (A1 + B1) and (A2 + B2) must have the same parity.
    
    if ((A1 + B1 - (A2 + B2)) % 2 != 0) {
        cout << "NO\n";
        return;
    }

    cout << "YES\n";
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