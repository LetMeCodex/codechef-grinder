# [Bear and Segment 01 (SEGM01)](https://www.codechef.com/problems/SEGM01)

- **Difficulty Rating**: 1150
- **Solved in**: 1 attempt(s)

---

## Problem Summary

Given a binary string consisting of characters `'0'` and `'1'`, we need to determine if all the `'1'`s in the string form a **single contiguous segment**. This means:
1. There must be at least one `'1'` in the string.
2. All occurrences of `'1'` must appear together without any `'0'`s in between them.

If these conditions are met, output `YES`; otherwise, output `NO`.

---

## Intuition & Mathematical Observation

To check if all `'1'`s form a single contiguous block, we can track the positions of the first and last occurrences of the character `'1'` in the string:

1. **Count `'1'`s**: If the total count of `'1'`s is `0`, the condition fails immediately, so we output `NO`.
2. **Find Bounds**: We find the index of the first `'1'` (`first_one`) and the last `'1'` (`last_one`).
3. **Check Continuity**: If all characters strictly between `first_one` and `last_one` are also `'1'`, then the `'1'`s form a single unbroken segment. If we encounter any `'0'` in this range, it means the `'1'`s are split, so the answer is `NO`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N)$ per test case, where $N$ is the length of the string. We iterate through the string a constant number of times (once to find the indices/count and once to validate the segment).
- **Space Complexity**: $\mathcal{O}(N)$ to store the string, or $\mathcal{O}(1)$ auxiliary space.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s;
    cin >> s;
    
    int first_one = -1;
    int last_one = -1;
    int count_ones = 0;
    
    for (int i = 0; i < s.length(); ++i) {
        if (s[i] == '1') {
            if (first_one == -1) {
                first_one = i;
            }
            last_one = i;
            count_ones++;
        }
    }
    
    // If there are no '1's, it's invalid
    if (count_ones == 0) {
        cout << "NO\n";
        return;
    }
    
    // Check if all characters between first_one and last_one are '1'
    bool valid = true;
    for (int i = first_one; i <= last_one; ++i) {
        if (s[i] == '0') {
            valid = false;
            break;
        }
    }
    
    if (valid) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }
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