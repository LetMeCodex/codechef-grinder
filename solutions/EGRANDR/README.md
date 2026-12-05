# [Andrash and Stipendium (EGRANDR)](https://www.codechef.com/problems/EGRANDR)

- **Difficulty Rating**: 1299
- **Solved in**: 1 attempt(s)

---

## Problem Summary

Andrash is eligible for a stipend if his semester grades meet **all** of the following criteria:
1. He must not have any failing grades (a grade of `2`).
2. He must have achieved at least one top grade (a grade of `5`).
3. His grade point average (GPA) must be at least `4.0`. The GPA is calculated as the arithmetic mean of all his grades.

Given the number of exams and the grades obtained in each exam, we need to determine whether Andrash qualifies for the stipend. Output `"Yes"` if he satisfies all conditions, and `"No"` otherwise.

---

## Intuition & Mathematical Observation

To solve this problem efficiently, we can process the given grades in a single pass while tracking three key metrics:
1. **Presence of a failing grade (`2`)**: We maintain a boolean flag `has_fail` which is set to `true` if any grade equals `2`. If `has_fail` is true at the end, the first condition fails.
2. **Presence of a top grade (`5`)**: We maintain a boolean flag `has_five` which is set to `true` if any grade equals `5`. This satisfies the second condition.
3. **Average Grade Calculation**: Instead of using floating-point division (which can introduce precision issues), we can check the GPA condition $\frac{\text{sum}}{n} \ge 4.0$ by cross-multiplying. This transforms the inequality into $\text{sum} \ge 4 \times n$, which can be checked entirely using integer arithmetic (`sum >= 4LL * n`).

Finally, Andrash gets the stipend if and only if:
- `has_fail` is `false`
- `has_five` is `true`
- `sum >= 4 * n`

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, where $N$ is the number of exams. We iterate through the list of grades once to compute the sum and check the conditions.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, as we only use a few variables to store the sum and flags.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    long long sum = 0;
    bool has_fail = false;
    bool has_five = false;
    
    for (int i = 0; i < n; ++i) {
        int score;
        cin >> score;
        sum += score;
        if (score == 2) {
            has_fail = true;
        }
        if (score == 5) {
            has_five = true;
        }
    }
    
    // Check conditions:
    // 1. No failed exams (no grade of 2)
    // 2. At least one full score (grade of 5)
    // 3. GPA not less than 4.0 (sum / n >= 4.0 -> sum >= 4 * n)
    if (!has_fail && has_five && (sum >= 4LL * n)) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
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