# [Hard Sequence (HRDSEQ)](https://www.codechef.com/problems/HRDSEQ)
- **Difficulty Rating**: 1278
- **Solved in**: 1 attempt(s)

---

## Problem Summary
We are asked to generate a sequence according to the following rules, starting with $1$-based indexing:
1. The first term of the sequence is $0$ (i.e., $seq[1] = 0$).
2. For any subsequent term $seq[i]$ (where $i > 1$):
   - Look at the previous term $x = seq[i-1]$.
   - If $x$ has not appeared anywhere before index $i-1$ in the sequence, then $seq[i] = 0$.
   - If $x$ has appeared before, let the most recent previous occurrence be at index $j$ ($j < i-1$). Then $seq[i] = (i-1) - j$ (the distance to its last occurrence).

For each test case, we are given an integer $N$. We need to find how many times the $N$-th element of the sequence appears within the first $N$ elements of the sequence.

---

## Intuition & Mathematical Observation
- The constraints on $N$ are small (typically $N \le 128$ for this problem). 
- Because the maximum value of $N$ is small, we can precompute the entire sequence up to the maximum possible value of $N$ (e.g., $128$) just once before processing the test cases.
- For each test case, we identify the target element $T = seq[N-1]$ (using $0$-based indexing in our code). Then, we simply count how many times $T$ appears in the prefix of length $N$ of our precomputed sequence.

---

## Complexity Analysis

- **Time Complexity**: 
  - **Precomputation**: We fill an array of size $N_{max} = 128$. For each of the $128$ elements, we scan backwards to find the last occurrence, taking $O(N_{max}^2)$ operations. This takes a negligible fraction of a millisecond.
  - **Per Test Case**: For each query $N$, we iterate through the prefix of length $N$ to count occurrences, which takes $O(N)$ operations ($N \le 128$).
  - **Total Time Complexity**: $O(N_{max}^2 + T \times N_{max})$ where $T$ is the number of test cases. This easily runs well within the time limit.

- **Space Complexity**: 
  - $O(N_{max})$ to store the sequence of size $128$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    // Optimize standard I/O operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int max_n = 128;
    vector<int> seq(max_n);
    seq[0] = 0;
    
    // Precompute the sequence up to 128 elements
    for (int i = 1; i < max_n; i++) {
        int x = seq[i - 1];
        int last_pos = -1;
        for (int j = i - 2; j >= 0; j--) {
            if (seq[j] == x) {
                last_pos = j;
                break;
            }
        }
        if (last_pos == -1) {
            seq[i] = 0;
        } else {
            seq[i] = (i - 1) - last_pos;
        }
    }

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int target = seq[n - 1];
        int count = 0;
        for (int i = 0; i < n; i++) {
            if (seq[i] == target) {
                count++;
            }
        }
        cout << count << "\n";
    }

    return 0;
}
```