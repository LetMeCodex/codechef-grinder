# [Hamming equivalent (P4169)](https://www.codechef.com/problems/P4169)

- **Difficulty Rating**: 1298
- **Solved in**: 1 attempt(s)

## Problem Summary
We are given a permutation $P$ of integers from $1$ to $N$. We are allowed to swap any two elements $P[i]$ and $P[j]$ if they have the same number of set bits (1s) in their binary representation. The goal is to determine whether we can completely sort the array $P$ in ascending order using any number of such valid swaps.

## Intuition & Mathematical Observation
The allowed operation states that elements with the same Hamming weight (number of set bits) can be swapped with each other freely. This forms independent groups of elements based on their set bit counts. Within each group, we can rearrange the elements in any arbitrary order.

For the entire permutation to be sorted into the target array (where each position $i$ (0-indexed) must ultimately contain the value $i + 1$), every element initially at index $i$ must be able to reach its correct sorted position. 

Since we can only swap elements that share the exact same number of set bits, an element $P[i]$ can only move to a position where the target value ($i + 1$) has the **same** number of set bits as $P[i]$. If there is even a single element $P[i]$ whose set bit count differs from the set bit count of its target position ($i + 1$), it can never reach its correct location, making it impossible to sort the array.

Thus, the condition for the array to be sortable is:
$$\text{countSetBits}(P[i]) == \text{countSetBits}(i + 1) \quad \text{for all } 0 \le i < N$$

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N \log(\max(P)))$
  For each of the $N$ elements, we count the number of set bits. Counting the set bits of a number takes time proportional to the number of bits, which is $\mathcal{O}(\log P[i])$. Thus, the total time complexity per test case is linear with respect to $N$.
  
- **Space Complexity**: $\mathcal{O}(N)$
  To store the permutation $P$ of size $N$.

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

// Function to count the number of set bits (1s) in the binary representation of x
int countSetBits(int x) {
    int count = 0;
    while (x > 0) {
        count += (x & 1);
        x >>= 1;
    }
    return count;
}

void solve() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (int i = 0; i < n; i++) {
        cin >> p[i];
    }

    // We can swap P[i] and P[j] if they have the same number of set bits.
    // This means within each group of elements having the same number of set bits,
    // we can rearrange them in any order.
    // For the entire array to be sortable, every element P[i] must end up in its
    // correct sorted position (which is i + 1, since it's a permutation of 1 to N).
    // Thus, P[i] and its target sorted value (i + 1) must have the same number of set bits.
    
    bool possible = true;
    for (int i = 0; i < n; i++) {
        int target = i + 1;
        if (countSetBits(p[i]) != countSetBits(target)) {
            possible = false;
            break;
        }
    }

    if (possible) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
}

int main() {
    // Optimize standard I/O operations for performance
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