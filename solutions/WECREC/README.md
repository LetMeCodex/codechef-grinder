# [WEC-REC (WECREC)](https://www.codechef.com/problems/WECREC)

- **Difficulty Rating**: 968
- **Solved in**: 1 attempt(s)

## Problem Summary

We are given $N$ scores, a threshold parameter $X$, and an integer $K$. We need to process the scores such that we consider at most $K$ distinct score values, starting from the highest scores downwards. From all occurrences of these top $K$ distinct scores, we sum up their total frequencies. Finally, we output the minimum between this total frequency and $X$.

## Intuition & Mathematical Observation

1. **Frequency Counting**: We first need to count how many times each score appears. Using a `std::map` with a `greater<int>` comparator allows us to automatically store and traverse the distinct scores in descending order (from highest to lowest).
2. **Greedy Selection**: Since we want to prioritize the highest scores and can include at most $K$ distinct score values (clusters), we iterate through our sorted map and accumulate the counts of the first $K$ distinct scores.
3. **Constraint Application**: The problem states that the final answer is capped at $X$. Therefore, the result for each test case is simply $\min(\text{eligible\_count}, X)$.

## Complexity Analysis

- **Time Complexity**: 
  - Inserting $N$ elements into the `std::map` takes $O(N \log N)$ time.
  - Traversing the map takes at most $O(N)$ time.
  - Overall Time Complexity per test case: **$O(N \log N)$**, which easily runs within the time limit for standard constraints.

- **Space Complexity**: 
  - The `std::map` stores at most $N$ unique elements.
  - Overall Space Complexity: **$O(N)$** to store the frequency map.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int N, X, K;
    cin >> N >> X >> K;
    
    // Map to store frequency of each score, sorted in descending order of the score
    map<int, int, greater<int>> score_counts;
    for (int i = 0; i < N; ++i) {
        int a;
        cin >> a;
        score_counts[a]++;
    }
    
    int eligible_count = 0;
    int clusters_counted = 0;
    
    // Greedily pick the top K distinct scores
    for (auto const& [score, count] : score_counts) {
        if (clusters_counted < K) {
            eligible_count += count;
            clusters_counted++;
        } else {
            break;
        }
    }
    
    // The answer is capped at X
    cout << min(eligible_count, X) << "\n";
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