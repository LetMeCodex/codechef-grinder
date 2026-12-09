# [Traffic Light (TRAFFICLIGHT)](https://www.codechef.com/problems/TRAFFICLIGHT)

- **Difficulty Rating**: -1
- **Solved in**: 3 attempt(s)

## Problem Summary

The problem revolves around a standard traffic light cycle. We are given three values:
- $G$: The duration (in seconds) for which the traffic light remains **Green**.
- $R$: The duration (in seconds) for which the traffic light remains **Red**.
- $T$: The exact time (in seconds) at which we need to check the state of the traffic light.

We need to determine whether the traffic light is **GREEN** or **RED** at time $T$. The traffic light typically starts with Green for $G$ seconds, followed by Red for $R$ seconds, and this pattern repeats indefinitely in a cyclic manner.

---

## Intuition & Mathematical Observation

Since the traffic light operates in repeating cycles of length $G + R$, the state of the light at any time $T$ depends only on the remainder of $T$ when divided by the total cycle length.

1. **Cycle Length**: The total duration of one complete cycle is $C = G + R$.
2. **Effective Time**: The position of time $T$ within the current cycle can be found using the modulo operator: 
   $$\text{time\_in\_cycle} = T \pmod{G + R}$$
3. **Light States within a Cycle**:
   - If $\text{time\_in\_cycle}$ falls in the range $[0, G)$, the light is **GREEN**.
   - If $\text{time\_in\_cycle}$ falls in the range $[G, G + R)$, the light is **RED**.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$. The solution uses basic arithmetic operations (addition, modulo, and comparison) which execute in constant time.
- **Space Complexity**: $\mathcal{O}(1)$. Only a few `long long` variables are used to store the input and intermediate calculations, requiring constant extra space.

---

## Solution Code

```cpp
#include <iostream>

int main() {
    // Optimize standard input/output streams for performance
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    long long G, R, T;
    if (std::cin >> G >> R >> T) {
        long long cycle_length = G + R;
        long long time_in_cycle = T % cycle_length;
        
        // If time_in_cycle is in the range [0, G), it's GREEN.
        // Otherwise (if time_in_cycle is in the range [G, G+R)), it's RED.
        if (time_in_cycle < G) {
            std::cout << "GREEN\n";
        } else {
            std::cout << "RED\n";
        }
    }
    
    return 0;
}
```