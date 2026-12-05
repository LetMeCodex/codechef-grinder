# [Eat Twice (EATTWICE)](https://www.codechef.com/problems/EATTWICE)
- **Difficulty Rating**: 1370
- **Solved in**: 2 attempt(s)

## Problem Summary
We are given a list of $N$ delicious dishes. Each dish is associated with a specific day $d$ (on which it can be eaten) and a tastiness value $v$. We want to choose **two** dishes to eat such that:
1. The two dishes are eaten on **different days**.
2. The sum of their tastiness values is **maximized**.

Find the maximum possible total tastiness.

---

## Intuition & Mathematical Observation
1. **Constraint on Days**: We cannot eat both dishes on the same day. Therefore, we should ideally pick the two most delicious dishes that belong to *distinct* days.
2. **Maximum Tastiness per Day**: If multiple dishes are available on the same day $d$, we only care about the one with the maximum tastiness, because we can only eat one dish per day and we want to maximize our total gain. Thus, for each day, we can store the maximum tastiness $v$ available.
3. **Finding the Top Two**: After finding the maximum tastiness for each unique day, the problem reduces to finding the **two largest tastiness values** across all valid days and summing them up. 

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N + M)$ per test case, where $N$ is the number of dishes and $M$ is the maximum day index. We iterate through the $N$ inputs to store the maximum tastiness per day and then iterate through the unique days (at most $N$) to find the two highest values.
- **Space Complexity**: $\mathcal{O}(M + N)$ to store the `max_tastiness` array of size $M + 1$ and the `used_days` vector.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    
    vector<long long> max_tastiness(m + 1, 0);
    vector<int> used_days;
    used_days.reserve(n);
    
    for (int i = 0; i < n; ++i) {
        int d;
        long long v;
        cin >> d >> v;
        if (max_tastiness[d] == 0) {
            used_days.push_back(d);
        }
        if (v > max_tastiness[d]) {
            max_tastiness[d] = v;
        }
    }
    
    long long first_max = 0, second_max = 0;
    
    for (int d : used_days) {
        long long v = max_tastiness[d];
        if (v > first_max) {
            second_max = first_max;
            first_max = v;
        } else if (v > second_max) {
            second_max = v;
        }
    }
    
    cout << first_max + second_max << "\n";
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