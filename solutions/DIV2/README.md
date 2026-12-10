# [Dividing by 2 (DIV2)](https://www.codechef.com/problems/DIV2)

- **Difficulty Rating:** 1213
- **Solved in:** 1 attempt(s)

---

## Problem Summary
Given an array $A$ of $N$ integers, we are allowed to perform an operation where any element $A[i]$ is replaced by $\lfloor A[i] / 2 \rfloor$. Our goal is to find the minimum total number of operations required to make all elements in the array equal. If it is impossible to make all elements equal, the output should reflect that.

---

## Intuition & Mathematical Observation
1. **Monotonicity of Operations:** Each operation strictly decreases (or keeps unchanged if $0$) the value of an element by integer-dividing it by $2$. This forms a binary division tree for each number.
2. **Target Value Constraints:** 
   - No element can be increased; they can only decrease.
   - Therefore, the final equal target value cannot exceed the minimum element in the initial array (or more precisely, any valid target must be reachable by all elements).
   - In fact, the optimal target value must belong to the division chain of the minimum element in the array. Since the minimum element can only be divided by 2 repeatedly until it reaches $0$, we can inspect all numbers in this chain as potential target values.
3. **Search Space:** 
   - For a number $\le 10^9$, the number of division steps to reach $0$ is roughly $\log_2(10^9) \approx 30$.
   - This small number of steps allows us to test every possible value in the division chain of the minimum element as our target.
   - For each target, we calculate the operations needed for every element in the array using integer division. If all elements can reach the target, we sum up the operations and find the minimum overall total.

---

## Complexity Analysis

- **Time Complexity:** 
  - Finding the minimum element takes $O(N)$ time.
  - Generating the possible targets from the minimum element takes $O(\log(\min(A)))$ steps.
  - For each target, we iterate through the array of size $N$ and compute the division steps (taking at most $O(\log(\max(A)))$ per element).
  - Total Time Complexity: $O(N \log(\max(A)))$ per test case, which is extremely efficient and well within the time limits for $N \le 10^5$ and values up to $10^9$.

- **Space Complexity:** 
  - Storing the array $A$ takes $O(N)$ space.
  - Storing the possible targets takes $O(\log(\min(A)))$ space.
  - Total Space Complexity: $O(N)$ per testcase.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

// Function to find the minimum operations to make all elements equal to 'target'
// If it's impossible to reach 'target' from A[i], return -1.
long long get_ops(long long A_i, long long target) {
    if (A_i < target) return -1;
    long long ops = 0;
    while (A_i > target) {
        A_i /= 2;
        ops++;
    }
    if (A_i == target) return ops;
    return -1;
}

void solve() {
    int N;
    cin >> N;
    vector<long long> A(N);
    long long min_val = -1;
    
    for (int i = 0; i < N; i++) {
        cin >> A[i];
        if (min_val == -1 || A[i] < min_val) {
            min_val = A[i];
        }
    }

    long long min_total_ops = -1;

    // The target value must be reachable by all elements.
    // Therefore, the target value must be present as a prefix/ancestor in the division chain
    // of the minimum element in the initial array (since any element can only decrease).
    vector<long long> possible_targets;
    long long temp = min_val;
    while (temp >= 0) {
        possible_targets.push_back(temp);
        if (temp == 0) break;
        temp /= 2;
    }
    
    // Also include 0 just in case
    if (find(possible_targets.begin(), possible_targets.end(), 0) == possible_targets.end()) {
        possible_targets.push_back(0);
    }

    for (long long target : possible_targets) {
        long long current_ops = 0;
        bool possible = true;
        for (int i = 0; i < N; i++) {
            long long ops = get_ops(A[i], target);
            if (ops == -1) {
                possible = false;
                break;
            }
            current_ops += ops;
        }

        if (possible) {
            if (min_total_ops == -1 || current_ops < min_total_ops) {
                min_total_ops = current_ops;
            }
        }
    }

    cout << min_total_ops << "\n";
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