# Large Differences (HIDIF)
- **Difficulty Rating**: 1294
- **Solved in**: 1 attempt(s)

## Problem Summary

Given an array $A$ of $N$ integers and an integer $K$. We can choose an index $i$ ($0 \le i < N$) and replace $A[i]$ with any integer $x$ such that $1 \le x \le K$. The goal is to maximize the sum of absolute differences between adjacent elements in the array: $\sum_{i=0}^{N-2} |A[i] - A[i+1]|$.

## Intuition & Mathematical Observation

The problem asks us to maximize the sum of adjacent differences. Let the sum be $S = \sum_{i=0}^{N-2} |A[i] - A[i+1]|$.
When we choose to replace an element $A[i]$ with a new value $x$, the sum $S$ changes. The terms in the sum that are affected are those involving $A[i]$:
- If $i > 0$, the term $|A[i-1] - A[i]|$ is affected.
- If $i < N-1$, the term $|A[i] - A[i+1]|$ is affected.

If $A[i]$ is replaced by $x$, the change in the sum is:
$(|A[i-1] - x| + |x - A[i+1]|) - (|A[i-1] - A[i]| + |A[i] - A[i+1]|)$.
(For boundary elements, we only consider the relevant term).

To maximize the total sum, we want to maximize the contribution of each element to the sum. Consider an element $A[i]$. Its contribution to the total sum is $|A[i-1] - A[i]| + |A[i] - A[i+1]|$. When we replace $A[i]$ with $x$, we want to maximize $|A[i-1] - x| + |x - A[i+1]|$.

Let's analyze the expression $|a - x| + |x - b|$ for fixed $a$ and $b$, and a variable $x$ in the range $[1, K]$.
This expression represents the sum of distances from $x$ to $a$ and from $x$ to $b$.
Geometrically, on a number line, this sum is minimized when $x$ is between $a$ and $b$ (inclusive). The minimum value is $|a - b|$.
The sum is maximized when $x$ is as far as possible from both $a$ and $b$. This occurs at the boundaries of the allowed range for $x$.

In our problem, $a$ and $b$ are the neighbors of $A[i]$ (or $A[i-1]$ and $A[i+1]$ respectively). The allowed range for $x$ is $[1, K]$.
Therefore, to maximize $|A[i-1] - x| + |x - A[i+1]|$, the optimal value for $x$ will be either $1$ or $K$.

This observation is crucial: for any element $A[i]$ we choose to modify, the best replacement value $x$ from the range $[1, K]$ to maximize the sum of differences involving $A[i]$ will always be either $1$ or $K$.

So, the strategy is:
1. Calculate the initial sum of adjacent differences.
2. For each element $A[i]$ in the array:
   a. Consider replacing $A[i]$ with $1$. Calculate the new total sum.
   b. Consider replacing $A[i]$ with $K$. Calculate the new total sum.
3. The maximum among all these possibilities (including the initial sum where no operation is performed) is the answer.

Let the initial sum be $S_{initial} = \sum_{j=0}^{N-2} |A[j] - A[j+1]|$.
When we change $A[i]$ to $x$:
The old contribution of $A[i]$ to the sum was:
- If $i=0$: $|A[0] - A[1]|$
- If $i=N-1$: $|A[N-2] - A[N-1]|$
- If $0 < i < N-1$: $|A[i-1] - A[i]| + |A[i] - A[i+1]|$

The new contribution of $A[i]$ (now $x$) to the sum will be:
- If $i=0$: $|x - A[1]|$
- If $i=N-1$: $|A[N-2] - x|$
- If $0 < i < N-1$: $|A[i-1] - x| + |x - A[i+1]|$

The new total sum will be $S_{initial} - (\text{old contribution of } A[i]) + (\text{new contribution of } x)$.

We iterate through each $i$ from $0$ to $N-1$. For each $i$, we calculate the potential maximum sum by trying $x=1$ and $x=K$. We keep track of the overall maximum sum found.

Edge case: If $N=1$, there are no adjacent elements, so the sum of differences is always $0$.

## Complexity Analysis

- **Time Complexity**:
  - Reading input: $O(N)$ for each test case.
  - Calculating initial sum: $O(N)$.
  - Iterating through each element $A[i]$ to consider modifications: $N$ iterations.
  - Inside the loop, for each $A[i]$, we consider two replacement values ($1$ and $K$). For each replacement, we calculate the new contribution, which involves constant time operations (accessing neighbors and calculating absolute differences).
  - Total time for modifications: $N \times 2 \times O(1) = O(N)$.
  - Overall time complexity per test case: $O(N) + O(N) + O(N) = O(N)$.
  - With $T$ test cases, the total time complexity is $O(T \times N)$.

- **Space Complexity**:
  - We store the array $A$, which takes $O(N)$ space.
  - Other variables use constant space.
  - Overall space complexity per test case: $O(N)$.

## Solution Code

```cpp
#include <iostream> // Required for std::cin, std::cout
#include <vector>   // Required for std::vector
#include <algorithm> // Required for std::max, std::abs

// Function to solve a single test case
void solve() {
    int N;
    long long K; // K can be up to 2e6, but its values are used in differences.
                 // Storing K as long long is safe, though int would also work for K itself.
    std::cin >> N >> K;
    std::vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    // If N=1, there are no adjacent differences, so the sum is always 0.
    // No operation can change this.
    if (N == 1) {
        std::cout << 0 << "\n";
        return;
    }

    // Calculate the initial sum of adjacent differences
    long long initial_sum = 0;
    for (int i = 0; i < N - 1; ++i) {
        initial_sum += std::abs(A[i] - A[i+1]);
    }

    // Initialize max_total_sum with the initial sum (case where no operation is performed)
    long long max_total_sum = initial_sum;

    // Iterate through each element A[i] to consider changing it
    for (int i = 0; i < N; ++i) {
        // Calculate the contribution of A[i] to the sum *before* changing it.
        // This depends on whether A[i] has left/right neighbors.
        long long old_contribution = 0;
        if (i > 0) { // A[i] has a left neighbor A[i-1]
            old_contribution += std::abs(A[i-1] - A[i]);
        }
        if (i < N - 1) { // A[i] has a right neighbor A[i+1]
            old_contribution += std::abs(A[i] - A[i+1]);
        }

        // According to the analysis, the optimal value 'x' to replace A[i] with
        // will always be either 1 or K to maximize the sum of differences involving A[i].

        // Try replacing A[i] with x = 1
        long long new_contribution_x1 = 0;
        if (i > 0) {
            new_contribution_x1 += std::abs(A[i-1] - 1);
        }
        if (i < N - 1) {
            new_contribution_x1 += std::abs(1 - A[i+1]);
        }
        // Update max_total_sum: initial_sum - old_contribution (remove old terms) + new_contribution_x1 (add new terms)
        max_total_sum = std::max(max_total_sum, initial_sum - old_contribution + new_contribution_x1);

        // Try replacing A[i] with x = K
        long long new_contribution_xK = 0;
        if (i > 0) {
            new_contribution_xK += std::abs(A[i-1] - K);
        }
        if (i < N - 1) {
            new_contribution_xK += std::abs(K - A[i+1]);
        }
        // Update max_total_sum similarly
        max_total_sum = std::max(max_total_sum, initial_sum - old_contribution + new_contribution_xK);
    }

    std::cout << max_total_sum << "\n";
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t; // Number of test cases
    std::cin >> t;
    while (t--) {
        solve(); // Solve each test case
    }

    return 0;
}
```