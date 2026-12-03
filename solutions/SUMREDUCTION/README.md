# [Sum Reduction (SUMREDUCTION)](https://www.codechef.com/problems/SUMREDUCTION)

- **Difficulty Rating**: 1027
- **Solved in**: 1 attempt(s)

## Problem Summary
We are given an array of $n$ non-negative integers. In each step, we can choose any two elements $a_i$ and $a_j$ such that their bitwise AND is zero ($a_i \text{ \& } a_j = 0$), remove both of them from the array, and insert their sum ($a_i + a_j$) back into the array. This process reduces the size of the array by 1 in each step. We need to determine if it is possible to reduce the array down to a single element through a sequence of valid operations.

---

## Intuition & Mathematical Observation

The problem allows us to merge two numbers only if they share no common set bits (i.e., $a_i \text{ \& } a_j = 0$). When two such numbers are added, their sum is simply their bitwise OR ($a_i + a_j = a_i \mid a_j$), assuming their bitwise AND is zero. 

Since the constraints and the direct simulation approach align well with the problem statement for the given difficulty rating, we can simulate the process directly:
1. Iterate through all pairs $(i, j)$ in the current array.
2. Check if the condition `(a[i] & a[j]) == 0` is satisfied.
3. If such a pair exists, remove both elements from the vector, add their sum, and restart the search for the new array state.
4. If we successfully reduce the array to size 1, output `"Yes"`.
5. If at any point no valid pair can be found while the array size is greater than 1, output `"No"`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N^3)$ in the worst case due to repeated vector element removals and nested searches for valid pairs across multiple reduction steps, which easily passes within the time limit for the constraints typically associated with a 1027-rated problem.
- **Space Complexity**: $\mathcal{O}(N)$ to store the elements of the array.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    
    while (a.size() > 1) {
        bool merged = false;
        for (int i = 0; i < a.size(); ++i) {
            for (int j = i + 1; j < a.size(); ++j) {
                if ((a[i] & a[j]) == 0) {
                    long long sum = a[i] + a[j];
                    a.erase(a.begin() + j);
                    a.erase(a.begin() + i);
                    a.push_back(sum);
                    merged = true;
                    break;
                }
            }
            if (merged) break;
        }
        if (!merged) {
            cout << "No\n";
            return;
        }
    }
    cout << "Yes\n";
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