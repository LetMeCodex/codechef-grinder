# [Red and Blue Elements (REDBLUE7)](https://www.codechef.com/problems/REDBLUE7)
- **Difficulty Rating**: 1290
- **Solved in**: 1 attempt(s)

## Problem Summary
Given an array of $N$ positive integers, we need to partition it into two non-empty sets, Red and Blue. Let $S_R$ be the sum of elements in the Red set, $C_R$ be the count of elements in the Red set. Similarly, $S_B$ and $C_B$ are the sum and count for the Blue set. We want to maximize the value of $S_R \times C_B + S_B \times C_R$.

## Intuition & Mathematical Observation

The problem asks us to partition an array of $N$ numbers into two non-empty sets to maximize a specific objective function. Let the given array be $A = [a_1, a_2, \dots, a_N]$. We need to choose a subset of indices for the Red set and the remaining indices for the Blue set.

The objective function is $S_R \times C_B + S_B \times C_R$.
Let's consider the total sum of all elements, $S_{total} = \sum_{i=1}^N a_i$.
We know that $S_R + S_B = S_{total}$ and $C_R + C_B = N$.

Let's try to express the objective function in terms of one of the sets, say Red.
Suppose the Red set has $k$ elements ($C_R = k$). Then the Blue set will have $N-k$ elements ($C_B = N-k$).
The objective function becomes: $S_R \times (N-k) + S_B \times k$.

To maximize this expression, we should intuitively place the largest numbers in a way that benefits the objective function. Let's sort the array $A$ in descending order: $a_1 \ge a_2 \ge \dots \ge a_N$.

Consider the expression $S_R \times (N-k) + S_B \times k$.
If we assign the $k$ largest elements to the Red set, then $S_R = \sum_{i=1}^k a_i$ and $S_B = \sum_{i=k+1}^N a_i$.
The expression becomes: $(\sum_{i=1}^k a_i) \times (N-k) + (\sum_{i=k+1}^N a_i) \times k$.

Let's analyze the contribution of each element $a_i$ to the total sum.
If $a_i$ is in the Red set, it contributes $a_i \times C_B$ to the total value.
If $a_i$ is in the Blue set, it contributes $a_i \times C_R$ to the total value.

So, the total value is $\sum_{a_i \in Red} a_i \times C_B + \sum_{a_i \in Blue} a_i \times C_R$.

If we fix $C_R = k$ and $C_B = N-k$, to maximize the sum, we should assign the largest elements to the set that is multiplied by the larger count.
However, the counts $C_R$ and $C_B$ are also variables.

Let's go back to the expression: $(\sum_{i=1}^k a_i) \times (N-k) + (\sum_{i=k+1}^N a_i) \times k$.
We need to iterate through all possible values of $k$ (from $1$ to $N-1$, since both sets must be non-empty) and for each $k$, assign the $k$ largest elements to the Red set and the remaining $N-k$ elements to the Blue set. Then we calculate the value and find the maximum.

This approach seems correct because if we have sorted the array $a_1 \ge a_2 \ge \dots \ge a_N$, and we decide to have $k$ elements in the Red set, assigning the $k$ largest elements ($a_1, \dots, a_k$) to Red and the remaining ($a_{k+1}, \dots, a_N$) to Blue will maximize $S_R$ for a fixed $k$ and minimize $S_B$ for a fixed $k$. This greedy choice for $S_R$ and $S_B$ for a fixed split size $k$ is optimal for that $k$.

To efficiently calculate the sums $S_R$ and $S_B$, we can use prefix sums on the sorted array.
Let the sorted array be $a_0, a_1, \dots, a_{N-1}$ (using 0-based indexing).
Let $pref[i]$ be the sum of the first $i$ elements, i.e., $pref[i] = \sum_{j=0}^{i-1} a_j$.
$pref[0] = 0$.
$pref[i] = pref[i-1] + a_{i-1}$ for $i > 0$.

If we choose the first $k$ elements for the Red set (indices $0$ to $k-1$), then:
$C_R = k$
$S_R = pref[k]$
$C_B = N-k$
$S_B = pref[N] - pref[k]$ (sum of elements from index $k$ to $N-1$)

The value for a given $k$ is $pref[k] \times (N-k) + (pref[N] - pref[k]) \times k$.
We iterate $k$ from $1$ to $N-1$ and find the maximum value.

Example: $A = [10, 20, 30, 40]$
Sorted $A = [40, 30, 20, 10]$
$N = 4$.

Prefix sums:
$pref[0] = 0$
$pref[1] = 40$
$pref[2] = 40 + 30 = 70$
$pref[3] = 70 + 20 = 90$
$pref[4] = 90 + 10 = 100$

Try $k=1$:
Red set: $\{40\}$, $S_R = 40$, $C_R = 1$
Blue set: $\{30, 20, 10\}$, $S_B = 60$, $C_B = 3$
Value = $40 \times 3 + 60 \times 1 = 120 + 60 = 180$.
Using prefix sums: $k=1$. $S_R = pref[1] = 40$. $S_B = pref[4] - pref[1] = 100 - 40 = 60$.
Value = $40 \times (4-1) + 60 \times 1 = 40 \times 3 + 60 \times 1 = 120 + 60 = 180$.

Try $k=2$:
Red set: $\{40, 30\}$, $S_R = 70$, $C_R = 2$
Blue set: $\{20, 10\}$, $S_B = 30$, $C_B = 2$
Value = $70 \times 2 + 30 \times 2 = 140 + 60 = 200$.
Using prefix sums: $k=2$. $S_R = pref[2] = 70$. $S_B = pref[4] - pref[2] = 100 - 70 = 30$.
Value = $70 \times (4-2) + 30 \times 2 = 70 \times 2 + 30 \times 2 = 140 + 60 = 200$.

Try $k=3$:
Red set: $\{40, 30, 20\}$, $S_R = 90$, $C_R = 3$
Blue set: $\{10\}$, $S_B = 10$, $C_B = 1$
Value = $90 \times 1 + 10 \times 3 = 90 + 30 = 120$.
Using prefix sums: $k=3$. $S_R = pref[3] = 90$. $S_B = pref[4] - pref[3] = 100 - 90 = 10$.
Value = $90 \times (4-3) + 10 \times 3 = 90 \times 1 + 10 \times 3 = 90 + 30 = 120$.

Maximum value is 200.

The logic seems sound. The key is to sort the array and then iterate through all possible split points for the sorted array, assigning the first $k$ elements to one color and the rest to the other.

## Complexity Analysis

- **Time Complexity**:
    - Sorting the array takes $O(N \log N)$ time.
    - Calculating prefix sums takes $O(N)$ time.
    - Iterating through all possible values of $k$ (from $1$ to $N-1$) and calculating the value for each $k$ takes $O(N)$ time.
    - Therefore, the dominant factor is sorting, making the total time complexity $O(N \log N)$.

- **Space Complexity**:
    - We use a vector to store the input array, which takes $O(N)$ space.
    - We use a vector for prefix sums, which also takes $O(N)$ space.
    - Therefore, the total space complexity is $O(N)$.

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
    
    // Sort the array in descending order.
    // This ensures that when we consider splitting the array into two parts,
    // the first part will always contain the largest elements.
    sort(a.rbegin(), a.rend());
    
    // Calculate prefix sums.
    // pref[i] will store the sum of the first i elements of the sorted array.
    // pref[0] = 0
    // pref[i] = a[0] + a[1] + ... + a[i-1]
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; i++) {
        pref[i + 1] = pref[i] + a[i];
    }
    
    // Initialize max_val to a very small number.
    // Since elements are positive, the minimum possible sum is positive,
    // but using a very small negative number is a safe initialization.
    long long max_val = -2e18; // A sufficiently small value, considering constraints.
    
    // Iterate through all possible split points.
    // k represents the number of elements in the Red set (C_R).
    // k ranges from 1 to n-1 because both sets must be non-empty.
    for (int k = 1; k < n; k++) {
        // If Red set has k elements, they are the k largest elements (a[0]...a[k-1]).
        long long s_r = pref[k]; // Sum of the first k elements.
        long long c_r = k;       // Count of elements in Red set.
        
        // The Blue set will have the remaining n-k elements.
        long long s_b = pref[n] - pref[k]; // Sum of elements from index k to n-1.
        long long c_b = n - k;             // Count of elements in Blue set.
        
        // Calculate the objective function value for this split.
        long long current_val = s_r * c_b + s_b * c_r;
        
        // Update the maximum value found so far.
        max_val = max(max_val, current_val);
    }
    
    // Output the maximum achievable value.
    cout << max_val << "\n";
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t; // Read the number of test cases.
    while (t--) {
        solve(); // Solve each test case.
    }
    
    return 0;
}
```