# [Chefina and Swaps (CHFNSWPS)](https://www.codechef.com/problems/CHFNSWPS)

- **Difficulty Rating**: -1
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given two arrays, $A$ and $B$, each of size $N$. In one operation, we can choose any element from $A$ and any element from $B$ and swap them. Our goal is to make the multiset of elements in $A$ equal to the multiset of elements in $B$ with the minimum total cost. 

The cost of swapping two elements $x$ and $y$ is defined as $\min(x, y)$. We need to output the minimum total cost required, or `-1` if it is impossible to make the two arrays identical.

---

## Intuition & Mathematical Observation

1. **Feasibility Check**: 
   - If we combine all elements of array $A$ and array $B$, the total count of each unique element across both arrays **must be even**. If any element appears an odd number of times in total, it's impossible to divide them equally between $A$ and $B$, so we output `-1`.

2. **Identifying Discrepancies**:
   - For each unique element, we count its frequency in $A$ (`countA`) and in $B$ (`countB`).
   - If an element appears more times in $A$ than in $B$, the excess instances in $A$ need to be sent over to $B$. Similarly, excess instances in $B$ need to be sent to $A$.
   - Specifically, if the difference between counts is `diff`, we need to collect `diff / 2` instances of that element into a list of elements to be swapped (`to_swap`).

3. **Optimal Swapping Strategy**:
   - Once we have the list of elements that need to be swapped, we sort them in ascending order.
   - To swap two elements $x$ and $y$ (where $x \le y$), we have two choices:
     1. **Direct Swap**: Swap $x$ and $y$ directly between $A$ and $B$ at cost $x$.
     2. **Indirect Swap (via Global Minimum)**: Use the absolute minimum element in the entire input (let's call it `global_min`) as an intermediary. We swap $x$ with `global_min`, and then swap $y$ with `global_min`. This effectively moves $x$ and $y$ to their correct arrays using `global_min` twice, incurring a total cost of $2 \times \text{global\_min}$.
   - By pairing the smallest elements in `to_swap` with the largest elements in `to_swap` (i.e., pairing `to_swap[i]` with `to_swap[m - 1 - i]`), the cost for each pair becomes $\min(\text{to\_swap}[i], 2 \times \text{global\_min})$.

---

## Complexity Analysis

- **Time Complexity**: 
  - Counting frequencies using `std::map` takes $O(N \log N)$ time per test case.
  - Sorting the `to_swap` vector takes $O(M \log M)$ time, where $M$ is the number of elements to swap ($M \le 2N$).
  - Overall Time Complexity: **$O(N \log N)$** per test case.

- **Space Complexity**: 
  - Storing the arrays, maps, and the `to_swap` vector takes proportional memory to the size of the arrays.
  - Overall Space Complexity: **$O(N)$**.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    map<long long, int> freq;
    long long global_min = 2e9 + 7;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        freq[a[i]]++;
        global_min = min(global_min, a[i]);
    }
    for (int i = 0; i < n; i++) {
        cin >> b[i];
        freq[b[i]]++;
        global_min = min(global_min, b[i]);
    }

    // Check if the total frequency of each element is even
    for (auto const& [val, count] : freq) {
        if (count % 2 != 0) {
            cout << -1 << "\n";
            return;
        }
    }

    // Count frequencies in A and B separately to find elements to swap
    map<long long, int> countA, countB;
    for (int i = 0; i < n; i++) countA[a[i]]++;
    for (int i = 0; i < n; i++) countB[b[i]]++;

    vector<long long> to_swap;
    for (auto const& [val, count] : countA) {
        int b_count = countB[val];
        int diff = count - b_count;
        if (diff % 2 != 0) {
            cout << -1 << "\n";
            return;
        }
        // If A has more of 'val' than B, we need to send some 'val's to B
        if (diff > 0) {
            for (int k = 0; k < diff / 2; k++) {
                to_swap.push_back(val);
            }
        }
    }

    for (auto const& [val, count] : countB) {
        int a_count = countA[val];
        int diff = count - a_count;
        if (diff > 0) {
            for (int k = 0; k < diff / 2; k++) {
                to_swap.push_back(val);
            }
        }
    }

    sort(to_swap.begin(), to_swap.end());
    
    long long total_cost = 0;
    int m = to_swap.size();
    
    // Calculate optimal cost by choosing between direct swap or using global minimum
    for (int i = 0; i < m / 2; i++) {
        long long direct = to_swap[i];
        long long indirect = 2 * global_min;
        total_cost += min(direct, indirect);
    }

    cout << total_cost << "\n";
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