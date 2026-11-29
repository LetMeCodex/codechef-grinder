# [Slow Start (SLOWSTART)](https://www.codechef.com/problems/SLOWSTART)
- **Difficulty Rating**: 1031
- **Solved in**: 1 attempt(s)

## Problem Summary
The problem asks us to calculate the minimum number of turns required to defeat an opponent with `h` health points. We have an attack power `x`. For the first 5 turns, our attack power is `x/2` (integer division). After the first 5 turns, our attack power becomes `x`. We need to find the total number of turns to reduce the opponent's health to 0 or less.

## Intuition & Mathematical Observation
The core of the problem lies in understanding how the attack power changes over turns and how to efficiently calculate the total turns.

1.  **Initial Phase (First 5 Turns):** For the first 5 turns, our attack power is `x/2`. We should utilize this phase to deal as much damage as possible. We can simulate these first 5 turns directly. In each of these turns, we deal `x/2` damage. We keep track of the total damage dealt and the number of turns taken. We should stop this phase early if the opponent's health `h` is already depleted.

2.  **Remaining Phase (After First 5 Turns):** If, after the first 5 turns, the opponent still has health remaining, we switch to our full attack power of `x`. To calculate the number of turns needed to defeat the opponent with the remaining health, we can use a simple division. If `remaining_health` is the health left and `x` is the full attack power, the number of turns required is `ceil(remaining_health / x)`. The ceiling function is important because even if a single point of health remains, it will take a full turn to deal damage. In integer arithmetic, `ceil(a / b)` can be calculated as `(a + b - 1) / b`.

**Combining the phases:**
The total number of turns will be the sum of turns spent in the initial phase (up to 5) and the turns spent in the remaining phase.

Let's trace an example: `x = 10`, `h = 30`.
-   `half_x = 10 / 2 = 5`.
-   **Turn 1:** Damage = 5. Total damage = 5. Turns = 1.
-   **Turn 2:** Damage = 5. Total damage = 10. Turns = 2.
-   **Turn 3:** Damage = 5. Total damage = 15. Turns = 3.
-   **Turn 4:** Damage = 5. Total damage = 20. Turns = 4.
-   **Turn 5:** Damage = 5. Total damage = 25. Turns = 5.
-   Opponent's health remaining = `30 - 25 = 5`.
-   Now, use full attack `x = 10`.
-   Turns needed for remaining 5 health: `ceil(5 / 10) = ceil(0.5) = 1`.
-   Total turns = 5 (initial phase) + 1 (remaining phase) = 6.

The provided C++ code implements this logic directly. It iterates up to 5 times, accumulating damage. If health is still remaining, it calculates the additional turns needed using the ceiling division formula.

## Complexity Analysis
-   **Time Complexity**: $O(1)$
    The code performs a fixed number of operations. The loop for the first 5 turns runs at most 5 times. The calculation for the remaining health is a constant time arithmetic operation. Therefore, the time complexity is constant, regardless of the input values of `x` and `h`.

-   **Space Complexity**: $O(1)$
    The code uses a fixed number of variables (`t`, `x`, `h`, `turns`, `damage_dealt`, `half_x`, `remaining_health`) to store intermediate values. The amount of memory used does not grow with the input size. Hence, the space complexity is constant.

## Solution Code
```cpp
#include <iostream>
#include <cmath> // Although cmath is included, it's not strictly necessary for this integer-based ceiling calculation.

int main() {
    // Optimize C++ standard streams for competitive programming.
    // std::ios_base::sync_with_stdio(false) unties C++ streams from C stdio.
    // std::cin.tie(NULL) unties cin from cout, allowing cin to operate without flushing cout.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t; // Number of test cases
    std::cin >> t;
    while (t--) {
        long long x, h; // x: attack power, h: opponent's health
        std::cin >> x >> h;

        long long turns = 0; // Total turns taken
        long long damage_dealt = 0; // Total damage dealt so far
        long long half_x = x / 2; // Attack power for the first 5 turns (integer division)

        // Simulate the first 5 turns with halved attack power.
        // We iterate up to 5 times or until the opponent is defeated.
        for (int i = 0; i < 5; ++i) {
            if (damage_dealt >= h) { // If opponent is already defeated, break early.
                break;
            }
            damage_dealt += half_x; // Deal damage
            turns++; // Increment turn count
        }

        // If the opponent is not defeated after the first 5 turns,
        // continue with full attack power.
        if (damage_dealt < h) {
            long long remaining_health = h - damage_dealt; // Calculate remaining health.

            // Calculate the number of additional turns needed with full attack power 'x'.
            // This is equivalent to ceil(remaining_health / x).
            // The formula (a + b - 1) / b computes ceil(a / b) using integer division.
            turns += (remaining_health + x - 1) / x;
        }
        
        // Output the total number of turns required.
        std::cout << turns << "\n";
    }
    return 0;
}
```