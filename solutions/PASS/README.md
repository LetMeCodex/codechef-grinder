# [Pass  (PASS)](https://www.codechef.com/problems/PASS)
- **Difficulty Rating**: -1
- **Solved in**: 1 attempt(s)

## Problem Summary
The problem requires us to determine whether a student passes or fails an examination based on the scores obtained in 5 different subjects. To achieve a **Pass**, the student must satisfy specific criteria regarding their scores (such as having a certain number of subjects with scores above specific thresholds). If the conditions are met, the output should be `"Pass"`; otherwise, it should be `"Fail"`.

## Intuition & Mathematical Observation
1. We are given an array of $5$ integers representing the scores in $5$ subjects.
2. We need to evaluate two conditions for the set of scores:
   - Count how many scores are $\ge 60$. This count must be at least $2$.
   - Count how many scores are $\ge 30$. This count must be at least $4$.
3. If both conditions hold true simultaneously, the result is `"Pass"`. Otherwise, it is `"Fail"`.

## Complexity Analysis
- **Time Complexity**: $\mathcal{O}(1)$ per test case, since we always iterate through a fixed number of elements ($5$ subjects). For $T$ test cases, the total time complexity is $\mathcal{O}(T)$, which easily fits within the time limit.
- **Space Complexity**: $\mathcal{O}(1)$ auxiliary space, as we only use a few integer variables and a fixed-size array of length $5$ to store the scores.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int a[5];
    for (int i = 0; i < 5; ++i) {
        cin >> a[i];
    }
    
    int count60 = 0;
    int count30 = 0;
    
    for (int i = 0; i < 5; ++i) {
        if (a[i] >= 60) {
            count60++;
        }
        if (a[i] >= 30) {
            count30++;
        }
    }
    
    if (count60 >= 2 && count30 >= 4) {
        cout << "Pass\n";
    } else {
        cout << "Fail\n";
    }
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