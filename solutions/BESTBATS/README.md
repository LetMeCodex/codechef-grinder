# Top Batsmen (BESTBATS)
- **Difficulty Rating**: 1228
- **Solved in**: 1 attempt(s)

## Problem Summary

Given 11 player scores and an integer $k$, we need to find the number of ways to choose a team of $k$ players such that the $k$-th highest score in the chosen team is maximized. This means we want to find the number of distinct teams of size $k$ where the $k$-th player's score is equal to the $k$-th highest score among all 11 players.

## Intuition & Mathematical Observation

The problem asks us to count the number of ways to form a team of $k$ players such that the $k$-th highest score in that team is as high as possible. The highest possible score for the $k$-th player in any team of size $k$ will be determined by the $k$-th highest score among all 11 players.

Let's sort the 11 given scores in descending order. The score at index $k-1$ (0-indexed) in this sorted list is the $k$-th highest score overall. Let this score be $S$.

Any team of $k$ players that includes players with scores strictly greater than $S$ will have a $k$-th highest score that is greater than or equal to $S$. However, to maximize the $k$-th highest score, we are interested in teams where the $k$-th highest score is *exactly* $S$.

Consider the sorted list of scores. The top $k$ players in this sorted list will have scores greater than or equal to $S$.
If we form a team of $k$ players, and the $k$-th highest score in this team is $S$, it means:
1. All players in the team must have a score of at least $S$.
2. At least one player in the team must have a score of exactly $S$.

However, a simpler way to think about this is to identify the target score. The target score for the $k$-th player is the $k$-th highest score among all 11 players. Let this score be `threshold`.

To form a valid team of size $k$ where the $k$-th highest score is `threshold`, we must select players such that:
1. All players selected have a score greater than or equal to `threshold`.
2. Exactly $k$ players are selected.

If we select players whose scores are strictly greater than `threshold`, they will occupy the top positions in the sorted team. The remaining players must then be chosen from those who scored exactly `threshold` to ensure the $k$-th highest score is `threshold`.

Let's count:
- `total_threshold_count`: The total number of players who scored exactly `threshold`.
- `players_with_scores_greater_than_threshold`: The number of players who scored strictly greater than `threshold`.

If we select $k$ players, and the $k$-th highest score is `threshold`, it means we must select all `players_with_scores_greater_than_threshold` players (if they exist and are less than $k$), and then select the remaining `k - players_with_scores_greater_than_threshold` players from the `total_threshold_count` players who scored exactly `threshold`.

Let's refine this. After sorting the scores in descending order, the score at index $k-1$ is our `threshold`.
The players who will definitely be in our top $k$ if we aim for `threshold` as the $k$-th score are those whose scores are strictly greater than `threshold`. Let's say there are `num_greater` such players.
These `num_greater` players will occupy the first `num_greater` positions in any team of $k$ that has `threshold` as its $k$-th score.
The remaining $k - num\_greater$ players must be chosen from the players who scored exactly `threshold`.
The number of players who scored exactly `threshold` is `total_threshold_count`.
So, we need to choose `k - num_greater` players from `total_threshold_count` players.

The number of ways to do this is $\binom{\text{total\_threshold\_count}}{k - num\_greater}$.

Let's re-examine the code's logic.
The code sorts the scores in descending order.
`threshold = scores[k - 1]` correctly identifies the $k$-th highest score.
`total_threshold_count` counts all occurrences of `threshold` in the original 11 scores.
`needed_threshold_count` counts how many times `threshold` appears among the top $k$ scores in the sorted list. This is equivalent to `k - num_greater` in our refined logic. If `scores[i] == threshold` for $i < k$, it means that player is one of the top $k$ players and scored `threshold`.

The code then calculates `nCr(total_threshold_count, needed_threshold_count)`. This is exactly what we derived: choose `needed_threshold_count` players from the `total_threshold_count` players who scored `threshold`. This works because any player scoring strictly greater than `threshold` will automatically be placed before players scoring `threshold` when forming the top $k$. The `needed_threshold_count` ensures that we have exactly $k$ players in total, with the $k$-th score being `threshold`.

For example, if scores are [100, 90, 90, 80, 70, ...] and $k=3$.
Sorted scores: [100, 90, 90, 80, 70, ...]
`threshold` = `scores[2]` = 90.
`total_threshold_count` = 2 (two 90s).
`needed_threshold_count`:
`scores[0]` = 100 (not 90)
`scores[1]` = 90 (is 90)
`scores[2]` = 90 (is 90)
So, `needed_threshold_count` = 2.
The answer is `nCr(2, 2)` = 1. This means we must pick both 90s. The team would be {100, 90, 90}. The 3rd highest score is 90.

If scores are [100, 90, 80, 80, 80, ...] and $k=3$.
Sorted scores: [100, 90, 80, 80, 80, ...]
`threshold` = `scores[2]` = 80.
`total_threshold_count` = 3 (three 80s).
`needed_threshold_count`:
`scores[0]` = 100 (not 80)
`scores[1]` = 90 (not 80)
`scores[2]` = 80 (is 80)
So, `needed_threshold_count` = 1.
The answer is `nCr(3, 1)` = 3. This means we need to pick one 80 from the three available 80s. The teams could be {100, 90, 80_a}, {100, 90, 80_b}, {100, 90, 80_c}. In all these teams, the 3rd highest score is 80.

The logic seems sound. The key is that we are fixing the $k$-th highest score to be the $k$-th highest score overall. Any players scoring higher than this threshold must be included to maintain the rank. The remaining slots must be filled by players scoring exactly the threshold.

## Complexity Analysis

- **Time Complexity**:
    - Sorting the 11 scores takes $O(11 \log 11)$, which is constant time, $O(1)$.
    - Iterating through the 11 scores to find `total_threshold_count` takes $O(11)$, which is $O(1)$.
    - Iterating through the first $k$ scores (at most 11) to find `needed_threshold_count` takes $O(k)$, which is $O(1)$ since $k \le 11$.
    - The `nCr` function for small $n$ and $r$ (at most 11) takes $O(r)$ time, which is $O(1)$.
    - The main loop runs $t$ times.
    Therefore, the total time complexity per test case is $O(1)$. For $t$ test cases, it's $O(t)$.

- **Space Complexity**:
    - We use a `std::vector<int>` of size 11 to store scores, which is $O(1)$.
    - Other variables use constant extra space.
    Therefore, the space complexity is $O(1)$.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

// Function to calculate nCr (combinations)
// Handles cases where n and r are small (up to 11 in this problem)
long long nCr(int n, int r) {
    if (r > n || r < 0) return 0; // Invalid input
    if (r == 0 || r == n) return 1; // Base cases: choosing 0 or all items
    if (r > n - r) r = n - r; // Optimization: C(n, r) = C(n, n-r)
    
    long long res = 1;
    for (int i = 1; i <= r; ++i) {
        // Calculate (n-i+1)/i iteratively to avoid large intermediate values
        // and potential overflow if n and r were large.
        // For n <= 11, this is safe.
        res = res * (n - i + 1) / i;
    }
    return res;
}

void solve() {
    vector<int> scores(11);
    for (int i = 0; i < 11; ++i) {
        cin >> scores[i];
    }
    int k;
    cin >> k;

    // Sort scores in descending order.
    // This allows us to easily identify the k-th highest score.
    sort(scores.rbegin(), scores.rend());

    // The threshold score is the k-th highest score among all 11 players.
    // If k=1, it's the highest score. If k=11, it's the lowest score.
    int threshold = scores[k - 1];

    // Count the total number of players who achieved the 'threshold' score.
    int total_threshold_count = 0;
    for (int i = 0; i < 11; ++i) {
        if (scores[i] == threshold) {
            total_threshold_count++;
        }
    }

    // Count how many of the top k players (in the sorted list) scored exactly 'threshold'.
    // These are the players who *must* score 'threshold' to ensure the k-th highest score is 'threshold'.
    // Players scoring strictly greater than 'threshold' will occupy the top ranks.
    int needed_threshold_count = 0;
    for (int i = 0; i < k; ++i) {
        if (scores[i] == threshold) {
            needed_threshold_count++;
        }
    }

    // The problem reduces to choosing 'needed_threshold_count' players
    // from the 'total_threshold_count' players who scored exactly 'threshold'.
    // This is a combination problem: C(total_threshold_count, needed_threshold_count).
    cout << nCr(total_threshold_count, needed_threshold_count) << "\n";
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t; // Number of test cases
    cin >> t;
    while (t--) {
        solve(); // Solve each test case
    }
    return 0;
}
```