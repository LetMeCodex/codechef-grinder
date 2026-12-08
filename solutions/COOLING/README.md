# [Cooling Pies (COOLING)](https://www.codechef.com/problems/COOLING)

- **Difficulty Rating**: 1150
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are given $n$ pies, each with a specific weight, and $n$ cooling racks, each with a specific weight limit capacity. Our task is to place as many pies as possible onto the cooling racks such that the weight of each pie placed on a rack does not exceed that rack's weight capacity. Each pie can be placed on at most one rack, and each rack can hold at most one pie. We need to find the maximum number of pies that can be successfully cooled.

---

## Intuition & Mathematical Observation
This is a classic resource-matching problem that can be solved efficiently using a **Greedy Algorithm**. 

1. **Sorting**: If we sort both the pie weights and the rack weight capacities in ascending order, we can make optimal matching decisions.
2. **Greedy Choice**: 
   - Consider the lightest pie. To maximize our chances of successfully placing subsequent pies, we should match this lightest pie with the *smallest possible cooling rack* that can support its weight. 
   - By doing this, we save the larger racks for heavier pies that actually need them.
3. **Two-Pointer Technique**: 
   - We maintain two pointers: one for the pies (`pie_idx`) and one for the racks (`rack_idx`).
   - If the current rack can hold the current pie (`pies[pie_idx] <= racks[rack_idx]`), we successfully place the pie, increment both pointers, and increase our count.
   - If the current rack is too small for the current pie, it will certainly be too small for any remaining (heavier) pies. Therefore, we simply move to the next larger rack (`rack_idx++`) while keeping the pie pointer fixed.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(n \log n)$
  - Sorting both the `pies` and `racks` vectors of size $n$ takes $\mathcal{O}(n \log n)$ time.
  - The two-pointer traversal takes $\mathcal{O}(n)$ time.
  - Thus, the overall time complexity per test case is dominated by sorting: $\mathcal{O}(n \log n)$.

- **Space Complexity**: $\mathcal{O}(n)$
  - We store the weights of the pies and racks in vectors of size $n$, which requires $\mathcal{O}(n)$ auxiliary space.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> pies(n);
    vector<int> racks(n);
    
    for (int i = 0; i < n; ++i) {
        cin >> pies[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> racks[i];
    }
    
    // Sort both pies and racks to use a greedy approach
    sort(pies.begin(), pies.end());
    sort(racks.begin(), racks.end());
    
    int pie_idx = 0;
    int rack_idx = 0;
    int count = 0;
    
    // Match each pie with the smallest possible rack that can hold it
    while (pie_idx < n && rack_idx < n) {
        if (pies[pie_idx] <= racks[rack_idx]) {
            count++;
            pie_idx++;
            rack_idx++;
        } else {
            // If the current rack cannot hold the pie, try the next rack
            rack_idx++;
        }
    }
    
    cout << count << "\n";
}

int main() {
    // Optimize standard input/output streams for speed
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