# [Array Equality (ARREQU)](https://www.codechef.com/problems/ARREQU)
- **Difficulty Rating**: 1281
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks us to determine if it's possible to rearrange the elements of a given array $A$ of $N$ integers such that no two adjacent elements are equal. We need to output "Yes" if such a rearrangement is possible, and "No" otherwise. This must be done for multiple test cases.

## Intuition & Mathematical Observation

The core of this problem lies in a common combinatorial principle related to arranging elements to avoid adjacent duplicates.

1.  **Identify the bottleneck**: The most challenging elements to place without having duplicates adjacent are those that appear most frequently. If a particular element appears too many times, it might be impossible to separate all its occurrences with other elements.

2.  **Consider the most frequent element**: Let's say an element `X` appears `max_freq` times in the array. To ensure no two `X`'s are adjacent, we must place at least one other element between any two `X`'s.
    For example, if we have `max_freq` occurrences of `X`, we can visualize placing them like this:
    `X _ X _ X _ ... _ X`
    This arrangement requires `max_freq - 1` "slots" to be filled by other elements.

3.  **Counting available "other" elements**: The total number of elements in the array is `N`. If `max_freq` elements are `X`, then the number of "other" elements (elements not equal to `X`) is `N - max_freq`.

4.  **The critical condition**: For a valid rearrangement to be possible, we must have enough "other" elements to fill the `max_freq - 1` slots. That is, the number of "other" elements must be greater than or equal to the number of required slots:
    `N - max_freq >= max_freq - 1`

    Let's rearrange this inequality:
    `N + 1 >= 2 * max_freq`
    `max_freq <= (N + 1) / 2`

    This inequality states that the maximum frequency of any element must not exceed `(N + 1) / 2`. The term `(N + 1) / 2` effectively computes `ceil(N / 2.0)`.
    *   If `N` is odd, say `N=5`, then `(5+1)/2 = 3`. `ceil(5/2.0) = ceil(2.5) = 3`.
    *   If `N` is even, say `N=4`, then `(4+1)/2 = 2`. `ceil(4/2.0) = ceil(2.0) = 2`.

5.  **Sufficiency**: It's a known result that if this condition (`max_freq <= (N + 1) / 2`) holds, then a valid rearrangement is always possible. A constructive proof often involves placing the most frequent element in alternating positions, then filling the remaining slots with other elements.

6.  **Algorithm**:
    *   Count the frequency of each element in the array. An `unordered_map` is suitable for this.
    *   Find the maximum frequency (`max_freq`) among all elements.
    *   Check if `max_freq <= (N + 1) / 2`.
    *   If true, print "Yes". Otherwise, print "No".

## Complexity Analysis

*   **Time Complexity**: $O(N)$
    *   Reading $N$ elements and populating the `unordered_map`: On average, inserting $N$ elements into an `unordered_map` takes $O(N)$ time. In the worst-case scenario for `unordered_map` (due to hash collisions), it could degrade to $O(N^2)$, but this is rare with good hash functions and typical competitive programming test cases.
    *   Iterating through the `unordered_map` to find `max_freq`: If there are $M$ distinct elements ($M \le N$), this takes $O(M)$ time, which is at most $O(N)$.
    *   The final comparison and output take $O(1)$.
    *   Therefore, the overall time complexity per test case is $O(N)$ on average.

*   **Space Complexity**: $O(N)$
    *   The `unordered_map` stores the frequency of each distinct element. In the worst case, all $N$ elements in the array are distinct, requiring $N$ entries in the map.
    *   Thus, the space complexity is $O(N)$ in the worst case.

## Solution Code

```cpp
#include <bits/stdc++.h> // Includes iostream, vector, unordered_map, algorithm etc.

// Using namespace std; as requested by problem instructions
using namespace std;

void solve() {
    int n;
    cin >> n;
    unordered_map<int, int> counts; // Using unordered_map for optimal average time complexity
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        counts[x]++;
    }

    int max_freq = 0;
    // Iterate through the map to find the maximum frequency
    // 'pair' is a std::pair<const int, int> where 'first' is the element value and 'second' is its frequency.
    for (auto const& pair : counts) {
        max_freq = max(max_freq, pair.second); // Using std::max without std:: prefix due to using namespace std;
    }

    // The condition for a valid rearrangement is that the maximum frequency
    // of any element must not exceed (N + 1) / 2.
    // This is a standard result for problems asking to arrange elements
    // such that no two identical elements are adjacent.
    // Integer division (N + 1) / 2 correctly computes ceil(N / 2.0).
    // For example:
    // N=5: (5+1)/2 = 3. ceil(5/2.0) = ceil(2.5) = 3.
    // N=4: (4+1)/2 = 2. ceil(4/2.0) = ceil(2.0) = 2.
    if (max_freq <= (n + 1) / 2) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
}

int main() {
    // Fast I/O as requested by problem instructions
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t; // Read the number of test cases
    while (t--) { // Loop through each test case
        solve();
    }

    return 0;
}
```