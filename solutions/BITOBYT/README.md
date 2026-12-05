# [Byte to Bit (BITOBYT)](https://www.codechef.com/problems/BITOBYT)

- **Difficulty Rating**: 1395
- **Solved in**: 2 attempt(s)

---

## Problem Summary

We start at time $t = 0$ with a single active **bit**. Over time, the state of the data evolves cyclically according to the following rules:
1. A **bit** stays alive as a bit for $2$ milliseconds (from $t = 1$ to $t = 2$). At $t = 2$, it transforms into a **nibble** and splits/grows. Wait, let's look at the exact timeline per cycle:
   - **Bit phase**: Lasts for $2$ ms (intervals: $1$ to $2$).
   - **Nibble phase**: Lasts for $8$ ms (intervals: $3$ to $10$).
   - **Byte phase**: Lasts for $16$ ms (intervals: $11$ to $26$).
2. Total duration of one complete cycle is $2 + 8 + 16 = 26$ milliseconds.
3. At the end of the byte phase ($t = 26$), each byte gives rise to $2$ new bits for the next cycle, effectively doubling the number of active entities in each cycle (exponential growth).

Given a time $n$ (in milliseconds), we need to output the number of **bits**, **nibbles**, and **bytes** present at that exact moment.

---

## Intuition & Mathematical Observation

Since the cycle repeats every $26$ ms and the population doubles every cycle, we can use modular arithmetic to break down the time $n$:

1. **Cycle Number**: 
   Since time starts at $n = 1$, we can determine how many full $26$-ms cycles have passed by evaluating:
   $$\text{cycle} = \lfloor \frac{n - 1}{26} \rfloor$$

2. **Position within the current cycle**:
   The remainder tells us where we are inside the current $26$-ms cycle:
   $$\text{rem} = (n - 1) \pmod{26}$$

3. **Multiplier (Exponential Growth)**:
   At the start of each new cycle, the number of active components doubles. Therefore, the base multiplier for the current cycle is:
   $$\text{multiplier} = 2^{\text{cycle}}$$
   In C++, this is efficiently computed using the bitshift operator: `1LL << cycle`.

4. **State Determination**:
   Depending on the value of $\text{rem}$, the active entities will be in one of three phases:
   - **Bit phase** ($0 \le \text{rem} < 2$): Only bits are active. Number of bits = $\text{multiplier}$.
   - **Nibble phase** ($2 \le \text{rem} < 10$): Only nibbles are active. Number of nibbles = $\text{multiplier}$.
   - **Byte phase** ($10 \le \text{rem} < 26$): Only bytes are active. Number of bytes = $\text{multiplier}$.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per test case. We use direct mathematical formulas and bitwise shifting, resulting in constant-time execution. For $T$ test cases, the total time complexity is $\mathcal{O}(T)$.
- **Space Complexity**: $\mathcal{O}(1)$. Only a few `long long` variables are used to store the input and intermediate states.

---

## Solution Code

```cpp
#include <iostream>

using namespace std;

void solve() {
    long long n;
    cin >> n;
    
    // Each full cycle takes 26 ms (2 for bit, 8 for nibble, 16 for byte)
    long long cycle = (n - 1) / 26;
    long long rem = (n - 1) % 26;
    
    // Population doubles every cycle (2^cycle)
    long long multiplier = 1LL << cycle;
    
    long long bits = 0, nibbles = 0, bytes = 0;
    
    if (rem < 2) {
        bits = multiplier;
    } else if (rem < 10) { // 2 + 8 = 10
        nibbles = multiplier;
    } else {
        bytes = multiplier;
    }
    
    cout << bits << " " << nibbles << " " << bytes << "\n";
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