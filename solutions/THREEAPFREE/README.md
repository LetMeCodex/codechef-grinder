# [AP Free Sequences (THREEAPFREE)](https://www.codechef.com/problems/THREEAPFREE)
- **Difficulty Rating**: 1170
- **Solved in**: 1 attempt(s)

## Problem Summary
Given an array $A$ of $N$ integers, we need to determine whether it is an **Arithmetic Progression (AP) Free Sequence**. An array is defined as AP-free if there does **not** exist any triplet of indices $(i, j, k)$ such that $i < j < k$ and the elements $A[i], A[j], A[k]$ form an arithmetic progression in that order. 

Formally, we must check if there is any triplet $(i, j, k)$ with $i < j < k$ satisfying:
$$A[j] - A[i] = A[k] - A[j]$$

If such a triplet exists, output `NO`. Otherwise, output `YES`.

---

## Intuition & Mathematical Observation
An arithmetic progression of length 3 is defined by three terms where the difference between consecutive terms is constant. In terms of indices $i < j < k$, this condition translates to:
$$A[k] + A[i] = 2 \times A[j]$$

Given the constraints of the problem (typically $N$ is small enough for this difficulty rating), we can directly check all possible triplets $(i, j, k)$ where $0 \le i < j < k < N$. 

By iterating through all combinations of $i, j$, and $k$ and checking the AP condition:
- If we find a valid AP triplet, the sequence is not AP-free, so we print `NO` and terminate the test case.
- If we check all possible triplets and find none, the sequence is AP-free, so we print `YES`.

---

## Complexity Analysis

- **Time Complexity**: $\mathcal{O}(N^3)$
  We use three nested loops to iterate over all possible triplets $(i, j, k)$. The number of triplets is $\binom{N}{3} = \frac{N(N-1)(N-2)}{6}$, which runs well within the time limit for the given constraints at this difficulty level.
  
- **Space Complexity**: $\mathcal{O}(N)$
  To store the elements of the array $A$ of size $N$.

---

## Solution Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // Check all triplets (i, j, k) with i < j < k
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                if (a[j] - a[i] == a[k] - a[j]) {
                    cout << "NO\n";
                    return;
                }
            }
        }
    }

    cout << "YES\n";
}

int main() {
    // Optimize standard I/O operations for speed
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