# [La Liga (COOK82A)](https://www.codechef.com/problems/COOK82A)

- **Difficulty Rating**: 956
- **Solved in**: 1 attempt(s)

## Problem Summary
The problem asks us to determine whether **Barcelona** wins the La Liga title based on the outcomes of the final matchday involving four teams: Barcelona, Real Madrid, Eibar, and Malaga. 

For each test case, we are given the names of the teams and the number of goals they scored in their respective matches. Barcelona wins the league if and only to satisfy **both** of the following conditions:
1. **Real Madrid loses** their match (i.e., Real Madrid's goals < Malaga's goals).
2. **Barcelona wins** their match (i.e., Barcelona's goals > Eibar's goals).

If both conditions are met, the output should be `Barcelona`; otherwise, it should be `RealMadrid`.

## Intuition & Mathematical Observation
We are given 4 lines of input per test case, each containing a team name and their corresponding goal count. We can parse the input, store the goals for each of the four relevant teams, and then directly apply the problem's logical conditions using a conditional statement (`if-else`). 

Specifically:
- Extract `barca_goals` (against Eibar) and `eibar_goals`.
- Extract `real_goals` (against Malaga) and `malaga_goals`.
- Check if `real_goals < malaga_goals` and `barca_goals > eibar_goals`.

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(1)$ per test case, since we process a fixed number of inputs ($4$ lines per test case). For $T$ test cases, the total time complexity is $\mathcal{O}(T)$, which easily executes well within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ as we only use a few variables to store the goal counts and team names.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        int barca_goals = 0, real_goals = 0;
        int malaga_goals = 0, eibar_goals = 0;

        for (int i = 0; i < 4; i++) {
            string team;
            int goals;
            cin >> team >> goals;
            if (team == "Barcelona") {
                barca_goals = goals;
            } else if (team == "RealMadrid") {
                real_goals = goals;
            } else if (team == "Malaga") {
                malaga_goals = goals;
            } else if (team == "Eibar") {
                eibar_goals = goals;
            }
        }

        // Barcelona wins if Real Madrid loses (real_goals < malaga_goals)
        // AND Barcelona wins (barca_goals > eibar_goals).
        if (real_goals < malaga_goals && barca_goals > eibar_goals) {
            cout << "Barcelona\n";
        } else {
            cout << "RealMadrid\n";
        }
    }

    return 0;
}
```