# [Weapon Choice (WEPCH)](https://www.codechef.com/problems/WEPCH)

- **Difficulty Rating**: 1225
- **Solved in**: 1 attempt(s)

---

## Problem Summary
You are fighting a boss with total health $H$. You have two weapons to choose from:
1. **Gun**: Deals a constant damage of $X$ per hit.
2. **Laser**: Deals $Y_1$ damage for the first $K$ hits, and after that, it deals $Y_2$ damage for each subsequent hit.

You need to find the **minimum** number of total hits required to reduce the boss's health to $0$ or below, assuming you can choose either weapon exclusively from the start.

---

## Intuition & Mathematical Observation

To find the minimum hits needed, we can independently calculate the number of hits required if we use only the gun versus if we use only the laser, and then take the minimum of the two.

### 1. Calculating Gun Hits
The gun deals a fixed damage $X$ per hit. Since health must be reduced to $\le 0$, the number of hits needed is simply the ceiling of $\frac{H}{X}$. Using integer arithmetic to avoid floating-point inaccuracies, this is calculated as:
$$\text{gun\_hits} = \frac{H + X - 1}{X}$$

### 2. Calculating Laser Hits
The laser has a tiered damage system:
- The maximum damage the laser can deal in the first $K$ hits is $K \times Y_1$.
- We compare the boss's total health $H$ with this threshold:
  - **Case A ($H \le K \times Y_1$)**: The boss can be entirely defeated within the first $K$ hits using $Y_1$ damage. The number of hits is:
    $$\text{laser\_hits} = \frac{H + Y_1 - 1}{Y_1}$$
  - **Case B ($H > K \times Y_1$)**: The boss survives the first $K$ hits. We use up all $K$ hits at $Y_1$ damage, which reduces the health by $K \times Y_1$. The remaining health is $H - (K \times Y_1)$, which must be depleted using the reduced damage $Y_2$. The remaining hits are:
    $$\text{remaining\_hits} = \frac{(H - K \times Y_1) + Y_2 - 1}{Y_2}$$
    Thus, the total laser hits will be:
    $$\text{laser\_hits} = K + \text{remaining\_hits}$$

Finally, the answer is $\min(\text{gun\_hits}, \text{laser\_hits})$.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per test case, as the solution uses basic arithmetic operations. For $T$ test cases, the total time complexity is $\mathcal{O}(T)$.
- **Space Complexity**: $\mathcal{O}(1)$ since only a few variables are used to store the inputs and intermediate values.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long H, X, Y1, Y2, K;
    cin >> H >> X >> Y1 >> Y2 >> K;

    // 1. Calculate hits needed using the gun
    // Hits = ceil(H / X)
    long long gun_hits = (H + X - 1) / X;

    // 2. Calculate hits needed using the laser
    // The laser does Y1 damage for up to K hits, then Y2 damage.
    long long max_initial_damage = K * Y1;
    long long laser_hits = 0;

    if (H <= max_initial_damage) {
        // Boss can be defeated entirely within the first K hits using Y1 damage each.
        // Hits = ceil(H / Y1)
        laser_hits = (H + Y1 - 1) / Y1;
    } else {
        // Boss requires more than K hits.
        // First K hits deal (K * Y1) total damage.
        // Remaining health to be dealt by Y2 damage per hit:
        long long remaining_health = H - max_initial_damage;
        long long remaining_hits = (remaining_health + Y2 - 1) / Y2;
        laser_hits = K + remaining_hits;
    }

    // The minimum hits required is the minimum between gun and laser
    cout << min(gun_hits, laser_hits) << "\n";
}

int main() {
    // Optimize standard I/O operations for competitive programming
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