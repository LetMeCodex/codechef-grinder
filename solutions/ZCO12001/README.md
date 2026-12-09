# [Matched Brackets (ZCO12001)](https://www.codechef.com/problems/ZCO12001)

- **Difficulty Rating**: -1
- **Solved in**: 2 attempt(s)

---

## Problem Summary

We are given a sequence of opening and closing brackets, represented as numbers:
- `1` denotes an opening bracket `(`
- `2` denotes a closing bracket `)`

Our task is to find four values (using 1-based indexing for positions):
1. **Maximum nesting depth**: The maximum depth of parentheses.
2. **Position of the maximum depth**: The 1-based index where this maximum depth is first reached.
3. **Maximum length**: The maximum number of symbols (characters) contained in *any* contiguous matched pair of brackets (inclusive of the opening and closing brackets).
4. **Position of the maximum length**: The 1-based starting index of this longest matched bracket sequence.

---

## Intuition & Mathematical Observation

To solve this problem efficiently in a single pass without using an explicit stack data structure, we can track the current nesting depth on the fly:

1. **Tracking Depth**: 
   - Every time we encounter `1` (opening bracket), the `current_depth` increases by 1.
   - Every time we encounter `2` (closing bracket), the `current_depth` decreases by 1.
   - We can record the 1-based starting position of each nesting level using an array/vector (`depth_start`). When we are at a specific `current_depth` and see an opening bracket, `depth_start[current_depth + 1] = pos` records where this depth level began.

2. **Finding Maximum Depth**:
   - Whenever `current_depth` exceeds our recorded `max_depth`, we update `max_depth` and save the current position (`pos`).

3. **Finding Maximum Length**:
   - A matched bracket pair (from any level) closes when we encounter a `2`. 
   - The opening bracket corresponding to this closing bracket occurred at the position stored in `depth_start[current_depth]`.
   - The length of this matched bracket segment is given by `(current_position - start_position + 1)`.
   - If this length exceeds our recorded `max_len`, we update `max_len` and record its starting position (`start_pos`).

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$  
  We iterate through the sequence of length $N$ exactly once, performing constant-time $\mathcal{O}(1)$ operations at each step.
  
- **Space Complexity**: $\mathcal{O}(N)$  
  We use a lookup vector `depth_start` of size $N + 1$ to keep track of the starting positions for each depth level.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    // Optimize standard I/O operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    int max_depth = 0;
    int max_depth_pos = 0;
    
    int max_len = 0;
    int max_len_pos = 0;

    int current_depth = 0;
    
    // Using a vector to store the start positions for each depth level.
    // Since depth cannot exceed n, size n + 1 is sufficient.
    vector<int> depth_start(n + 1, 0); 
    
    // Also track the start position of the current top-level sequence for maximum length.
    int current_seq_start = 0;

    for (int i = 0; i < n; ++i) {
        int token;
        cin >> token;
        int pos = i + 1; // 1-based position

        if (token == 1) {
            current_depth++;
            depth_start[current_depth] = pos;
            
            if (current_depth == 1) {
                current_seq_start = pos;
            }

            if (current_depth > max_depth) {
                max_depth = current_depth;
                max_depth_pos = pos;
            }
        } else {
            // Closing bracket
            int start_pos = depth_start[current_depth];
            int length = pos - start_pos + 1;
            
            if (length > max_len) {
                max_len = length;
                max_len_pos = start_pos;
            }
            
            current_depth--;
        }
    }

    cout << max_depth << " " << max_depth_pos << " " << max_len << " " << max_len_pos << "\n";

    return 0;
}
```