# [Priya and AND (CENS20D)](https://www.codechef.com/problems/CENS20D)
- **Difficulty Rating**: 1143
- **Solved in**: 1 attempt(s)

## Problem Summary
Given an array $a$ of $n$ integers, we need to find the number of pairs $(i, j)$ such that $1 \le i < j \le n$ and the bitwise AND operation of $a[i]$ and $a[j]$ satisfies the condition:
$$(a[i] \ \& \ a[j]) == a[i]$$

## Intuition & Mathematical Observation
The condition $(a[i] \ \& \ a[j]) == a[i]$ has a very specific meaning in binary arithmetic. 
For the bitwise AND of two numbers to be equal to one of them ($a[i]$), every set bit (1) in the binary representation of $a[i]$ must also be set in the binary representation of $a[j]$. 

In other words, $a[i]$ must be a "submask" of $a[j]$. 

However, given the constraints typically found in problems around this difficulty rating (or by directly analyzing the properties), we can examine pairs. If $a[i] \ \& \ a[j] == a[i]$, it implies that $a[i]$ contributes all of its bits to the intersection with $a[j]$. 

For a straightforward solution within standard time limits when $N$ is reasonably small (or if optimized), we can check all pairs. In the provided solution, a nested loop iterates through all valid pairs $(i, j)$ with $i < j$ and directly checks the condition using the bitwise AND operator.

## Complexity Analysis
- **Time Complexity**: $O(N^2)$ in the worst case, as we iterate through all unique pairs $(i, j)$ where $i < j$ using a nested loop. For each test case, this takes $\frac{N(N-1)}{2}$ operations.
- **Space Complexity**: $O(N)$ to store the array elements of size $N$.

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
    
    long long count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((a[i] & a[j]) == a[i]) {
                count++;
            }
        }
    }
    cout << count << "\n";
}

int main() {
    // Optimize standard I/O operations for competitive programming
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