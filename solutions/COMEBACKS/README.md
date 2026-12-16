# [Artist Comebacks (COMEBACKS)](https://www.codechef.com/problems/COMEBACKS)
- **Difficulty Rating**: -1
- **Solved in**: 1 attempt(s)

## Problem Summary
We are given a sequence of artist appearances represented by an array $A$ of size $N$, where each element corresponds to an artist. An artist "comeback" is defined as an appearance of an artist who has previously appeared in the sequence, but *not* immediately prior to the current position (i.e., there was at least one other artist or a break in between their previous appearance and the current one). The goal is to count the total number of such comebacks in the given sequence.

## Intuition & Mathematical Observation
To track comebacks efficiently as we iterate through the sequence, we need to maintain a history of all artists seen so far. 

As we process each element $A[i]$ from left to right:
1. We check if the current artist $A[i]$ is different from the immediately preceding artist $A[i-1]$ (to ignore consecutive duplicate appearances, which represent a continuous performance rather than a comeback).
2. If $A[i] \neq A[i-1]$ and we have already encountered artist $A[i]$ earlier in the sequence, this qualifies as a valid **comeback**. We increment our counter.
3. We then record $A[i]$ as "seen" by inserting it into our collection.

A `std::set` (or a hash set) is ideal for keeping track of the unique artists seen up to the current index.

## Complexity Analysis
- **Time Complexity**: $\mathcal{O}(N \log N)$ per test case, where $N$ is the number of elements in the array. We iterate through the array of size $N$ once, and for each element, we perform logarithmic-time insertions and lookups in a `std::set`. Across all test cases, the total time complexity depends on the sum of $N$.
- **Space Complexity**: $\mathcal{O}(N)$ per test case, to store the array and the elements inside the `std::set`.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    set<int> seen;
    int comebacks = 0;

    for (int i = 0; i < n; i++) {
        if (i > 0 && a[i] != a[i - 1]) {
            if (seen.count(a[i])) {
                comebacks++;
            }
        }
        seen.insert(a[i]);
    }

    cout << comebacks << "\n";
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