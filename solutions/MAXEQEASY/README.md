# [Equal Pairs (Easy) (MAXEQEASY)](https://www.codechef.com/problems/MAXEQEASY)
- **Difficulty Rating**: 1338
- **Solved in**: 1 attempt(s)

## Problem Summary
Given an array of $N$ integers, we can perform an operation: choose an index $i$ and an integer $x$, and change $a_i$ to $x$. The goal is to maximize the number of pairs $(i, j)$ such that $i < j$ and $a_i = a_j$.

## Intuition & Mathematical Observation
The problem asks us to maximize the number of equal pairs in an array by changing some elements. The key insight is that to maximize pairs, we want to consolidate as many elements as possible into a few distinct values.

Consider the elements in the array. We have some non-zero elements and some zero elements.
If we have multiple occurrences of the same non-zero number, say $k$ occurrences of number $v$, these $k$ elements already form $\frac{k(k-1)}{2}$ pairs.

The zero elements are special. They can be changed to any value. To maximize the number of pairs, it's always optimal to change all zero elements to a value that is already present in the array and has the highest frequency among non-zero elements. Why? Because adding zeros to an existing group of identical numbers increases the size of that group, thereby increasing the number of pairs formed by that group. If we were to change zeros to a new, unique number, it would only form pairs with other zeros changed to that same number, which is less efficient than boosting an already large group.

Let's formalize this:
1. Count the frequencies of all non-zero numbers.
2. Count the total number of zeros.
3. Find the non-zero number with the maximum frequency. Let this maximum frequency be $max\_freq$.
4. If there are non-zero numbers, add all the zeros to the count of the most frequent non-zero number. This effectively means we are changing all zeros to become that most frequent non-zero number.
5. If there are no non-zero numbers (i.e., the array initially contains only zeros), we can pick any positive integer (e.g., 1) and change all zeros to that number. This will result in $N$ occurrences of that number, forming $\frac{N(N-1)}{2}$ pairs. The provided code implicitly handles this by initializing `max_freq_val` to 0 and `max_freq` to 0. If `freq` is empty, `max_freq_val` remains 0. Then `freq[0] += zeros` would effectively add all zeros to a count associated with the key 0. However, the problem statement implies we can change $a_i$ to *any* $x$. If the array is all zeros, we can change them all to 1, for example. The current code's logic of `freq[max_freq_val] += zeros;` when `freq` is empty would mean `freq[0] += zeros;`. Then, when calculating pairs, it would look at `freq[0]`. If `max_freq_val` is 0 and `max_freq` is 0, and `zeros` is $N$, then `freq[0]` becomes $N$. This correctly calculates pairs for the case where all elements are changed to a single value.

After consolidating the zeros, we iterate through the updated frequencies of all numbers (including the one that received the zeros) and sum up the number of pairs each group can form. For a group of size $k$, the number of pairs is $\frac{k(k-1)}{2}$.

**Example:**
Array: `[1, 0, 2, 0, 1, 0]`
$N = 6$
Zeros: 3
Frequencies of non-zero elements:
`1: 2`
`2: 1`

The non-zero element with the maximum frequency is `1` (frequency 2).
We add the 3 zeros to the count of `1`.
New frequency of `1`: $2 + 3 = 5$.
Frequency of `2`: $1$.

Now, calculate pairs:
For `1` (count 5): $\frac{5 \times (5-1)}{2} = \frac{5 \times 4}{2} = 10$ pairs.
For `2` (count 1): $\frac{1 \times (1-1)}{2} = 0$ pairs.

Total pairs = $10 + 0 = 10$.

## Complexity Analysis
- **Time Complexity**: $O(N \log N)$ or $O(N)$
    - Reading the input and populating the frequency map takes $O(N)$ time.
    - Iterating through the frequency map to find the maximum frequency takes $O(U)$ time, where $U$ is the number of unique non-zero elements. In the worst case, $U$ can be $O(N)$.
    - Adding zeros to the maximum frequency element is $O(1)$.
    - Iterating through the frequency map again to calculate total pairs takes $O(U)$ time.
    - If we use `std::map`, the insertion and access operations take $O(\log U)$ time. So, populating the map takes $O(N \log U)$. Finding max frequency and calculating pairs takes $O(U)$. The dominant factor would be $O(N \log U)$. Since $U \le N$, this is $O(N \log N)$.
    - If we use `std::unordered_map`, the average time complexity for map operations is $O(1)$, leading to an overall average time complexity of $O(N)$. However, the worst-case for `unordered_map` can be $O(N^2)$. Given the constraints and typical competitive programming scenarios, `unordered_map` is often faster in practice. The provided solution uses `std::map`.

- **Space Complexity**: $O(U)$
    - The `freq` map stores the frequencies of unique non-zero elements. In the worst case, all elements are unique and non-zero, so the space complexity is $O(N)$. If there are many duplicate non-zero elements, $U$ will be smaller than $N$.

## Solution Code
```cpp
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n); // Not strictly necessary to store the array, but used for reading input
    map<int, int> freq;
    int zeros = 0;
    
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] == 0) {
            zeros++;
        } else {
            freq[a[i]]++;
        }
    }
    
    // To maximize the number of pairs, we should assign all zeros
    // to the most frequent non-zero element already present in the array.
    // If there are no non-zero elements, we can assign all zeros to a single positive integer (e.g., 1).
    // The logic below handles both cases:
    // If freq is empty, max_freq_val remains 0 and max_freq remains 0.
    // Then freq[0] += zeros; effectively treats all zeros as a single group.
    
    int max_freq_val = 0; // Stores the value with the maximum frequency
    int max_freq = 0;     // Stores the maximum frequency found
    
    // Find the non-zero element with the highest frequency
    for (auto const& [val, count] : freq) {
        if (count > max_freq) {
            max_freq = count;
            max_freq_val = val;
        }
    }
    
    // Add all zeros to the element with maximum frequency.
    // If there were no non-zero elements, max_freq_val is 0, and this adds
    // all zeros to the count associated with key 0.
    freq[max_freq_val] += zeros;
    
    long long total_pairs = 0;
    // Calculate pairs for each group
    for (auto const& [val, count] : freq) {
        if (count >= 2) {
            // Number of pairs for a group of size 'count' is count * (count - 1) / 2
            total_pairs += (long long)count * (count - 1) / 2;
        }
    }
    
    cout << total_pairs << "\n";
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