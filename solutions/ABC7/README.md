# [AB or C (ABC7)](https://www.codechef.com/problems/ABC7)

- **Difficulty Rating**: 1373
- **Solved in**: 1 attempt(s)

## Problem Summary
We are given $N$ triplets of numbers $(A_i, B_i, C_i)$ for $i = 1, 2, \dots, N$. We need to choose exactly one number from each of the $N$ triplets such that the difference between the maximum and minimum values among the chosen numbers is minimized. We need to output this minimum possible difference.

---

## Intuition & Mathematical Observation

This problem can be transformed into the classic **"Smallest range covering elements from $K$ lists"** or **"Minimum window substring"** problem using the **Two-Pointer (Sliding Window)** technique.

1. **Flattening the Triplets**: 
   Instead of viewing the problem as choosing one from each triplet independently, we can collect all $3N$ numbers from all triplets into a single list. Along with each number, we store the index of the triplet it belongs to.
   
2. **Sorting**:
   We sort this combined list of pairs `(value, triplet_index)` in ascending order of their values.

3. **Sliding Window**:
   We want to find a contiguous subsegment in this sorted list that contains at least one number from every single triplet (i.e., $N$ distinct triplet indices represented). 
   - We use two pointers, `l` and `r`, to maintain a window $[l, r]$.
   - We expand the right pointer `r` to include elements until our window contains at least one element from all $N$ triplets (tracked via a frequency array `freq` and a `distinct_count`).
   - Once a valid window is found (i.e., `distinct_count == n`), we compute the difference `v[r - 1].first - v[l].first` and try to minimize our answer.
   - Then, we try to shrink the window from the left (`l++`) as much as possible while still maintaining the validity of the window, updating the minimum difference along the way.

---

## Complexity Analysis

- **Time Complexity**: 
  - Flattening and storing the $3N$ elements takes $O(N)$ time.
  - Sorting the $3N$ elements takes $O(N \log N)$ time.
  - The two-pointer traversal visits each element at most twice (once by `r` and once by `l`), taking $O(N)$ time.
  - Thus, the overall time complexity is **$O(N \log N)$** per test case.

- **Space Complexity**: 
  - We store $3N$ pairs in a vector and use a frequency array of size $N$.
  - Thus, the overall space complexity is **$O(N)$**.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<pair<int, int>> v; // {value, index_of_element}
    for (int i = 0; i < n; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        v.push_back({a, i});
        v.push_back({b, i});
        v.push_back({c, i});
    }

    sort(v.begin(), v.end());

    int m = v.size();
    int l = 0, r = 0;
    int distinct_count = 0;
    vector<int> freq(n, 0);
    int ans = 2e9;

    while (r < m) {
        if (freq[v[r].second] == 0) {
            distinct_count++;
        }
        freq[v[r].second]++;
        r++;

        while (distinct_count == n) {
            ans = min(ans, v[r - 1].first - v[l].first);
            freq[v[l].second]--;
            if (freq[v[l].second] == 0) {
                distinct_count--;
            }
            l++;
        }
    }

    cout << ans << "\n";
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