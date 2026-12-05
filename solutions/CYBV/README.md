# [The Begining Era Of Cyberverse (CYBV)](https://www.codechef.com/problems/CYBV)

- **Difficulty Rating**: 964
- **Solved in**: 1 attempt(s)

---

## Problem Summary
In this problem, we are given two integers:
- $N$: The number of kid cyborgs.
- $K$: The total number of weapons available to be distributed among the $N$ kid cyborgs.

We need to find the **maximum** number of weapons that the kid cyborg with the *minimum* number of weapons can receive, assuming we distribute all $K$ weapons as evenly as possible among the $N$ kids.

---

## Intuition & Mathematical Observation
To maximize the weapons of the kid who gets the least, we should distribute the total $K$ weapons as evenly as possible among all $N$ kids. 

When $K$ items are divided equally among $N$ people, the minimum number of items any single person receives is given by the integer (floor) division of $K$ by $N$, i.e., $\lfloor K / N \rfloor$. Any remainder weapons will be distributed as extras to some of the kids, which would only increase their share, but the minimum guaranteed share for *every* kid remains $\lfloor K / N \rfloor$.

Therefore, the answer for each test case is simply $K / N$.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per testcase. Since there are $T$ test cases, the overall time complexity is $\mathcal{O}(T)$, which easily executes well within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space as only a few variables are used.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    // Optimize standard I/O operations for competitive programming
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        long long n, k;
        cin >> n >> k;
        // The minimum number of weapons a kid cyborg can have is equivalent to 
        // the floor division of K by N when K weapons are distributed as evenly as possible.
        cout << k / n << "\n";
    }

    return 0;
}
```