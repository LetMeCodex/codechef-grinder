# Chef and Memory Limit (CBARG)
- **Difficulty Rating**: 1255
- **Solved in**: 1 attempt(s)

## Problem Summary
Chef is managing memory for a process. The process starts with 0 memory allocated. Chef is given a sequence of memory requirements $m_1, m_2, \dots, m_n$. For each requirement $m_i$, the process needs to have at least $m_i$ memory. If the current allocated memory is less than $m_i$, Chef must allocate the difference $(m_i - \text{current\_memory})$. The goal is to find the total amount of memory Chef had to allocate throughout the process.

## Intuition & Mathematical Observation
The core of the problem lies in understanding how memory is allocated. The process starts with 0 memory. For each step $i$, we are given a required memory $m_i$.

Let $C_{i-1}$ be the memory allocated *before* considering the $i$-th requirement. Initially, $C_0 = 0$.
For the $i$-th requirement $m_i$:
- If $m_i > C_{i-1}$, Chef must allocate an additional $m_i - C_{i-1}$ memory. The new current memory becomes $C_i = m_i$.
- If $m_i \le C_{i-1}$, Chef does not need to allocate any *additional* memory. The current memory remains $C_i = m_i$. This is because the problem states "the process needs to have at least $m_i$ memory". If the current memory is already greater than or equal to $m_i$, no new allocation is strictly necessary to meet this specific requirement. The current memory *effectively* becomes $m_i$ for the *next* step's comparison, as the process might shrink its memory usage.

The total allocated memory is the sum of all the *additional* memory Chef had to allocate.

Let's trace an example:
Suppose $n=4$ and the memory requirements are $m = [2, 5, 3, 6]$.

1. **Initial state**: `current_memory = 0`, `total_allocated_memory = 0`.

2. **Requirement $m_1 = 2$**:
   - $m_1 (2) > \text{current\_memory} (0)$.
   - Allocate $2 - 0 = 2$.
   - `total_allocated_memory = 0 + 2 = 2`.
   - `current_memory = 2`.

3. **Requirement $m_2 = 5$**:
   - $m_2 (5) > \text{current\_memory} (2)$.
   - Allocate $5 - 2 = 3$.
   - `total_allocated_memory = 2 + 3 = 5`.
   - `current_memory = 5`.

4. **Requirement $m_3 = 3$**:
   - $m_3 (3) \le \text{current\_memory} (5)$.
   - No additional allocation needed.
   - `current_memory` effectively becomes $3$ for the next step's comparison. (The problem implies that the process can reduce its memory usage if the requirement is lower. The `current_memory` variable in the code reflects this. If $m < \text{current\_memory}$, we update `current_memory = m`.)

5. **Requirement $m_4 = 6$**:
   - $m_4 (6) > \text{current\_memory} (3)$.
   - Allocate $6 - 3 = 3$.
   - `total_allocated_memory = 5 + 3 = 8`.
   - `current_memory = 6`.

The final `total_allocated_memory` is 8.

The logic in the code directly implements this:
- `current_memory` tracks the memory allocated *after* the previous step.
- `total_allocated_memory` accumulates the differences.
- If `m > current_memory`, we add `m - current_memory` to `total_allocated_memory` and update `current_memory` to `m`.
- If `m < current_memory`, we only update `current_memory` to `m`. This is crucial because the process can shrink its memory footprint. The next allocation will be based on this potentially smaller `current_memory`.

## Complexity Analysis
- **Time Complexity**: $O(N)$
  The code iterates through the $N$ memory requirements exactly once. Inside the loop, operations are constant time. Therefore, the total time complexity is linear with respect to the number of test cases $T$ and the number of memory requirements $N$ per test case. If $N$ is the maximum number of memory requirements across all test cases, the complexity is $O(T \cdot N)$. However, if we consider the total number of inputs across all test cases, it's $O(\sum N)$. For a single test case, it's $O(N)$.

- **Space Complexity**: $O(1)$
  The solution uses a few variables (`t`, `n`, `current_memory`, `total_allocated_memory`, `m`) to store the state. The amount of memory used does not depend on the input size $N$. Thus, the space complexity is constant.

## Solution Code
```cpp
#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

int main() {
    // Optimize C++ standard streams for competitive programming
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t; // Number of test cases
    std::cin >> t;
    while (t--) {
        int n; // Number of memory requirements
        std::cin >> n;

        long long current_memory = 0; // Memory currently allocated to the process
        long long total_allocated_memory = 0; // Total memory allocated throughout the process

        for (int i = 0; i < n; ++i) {
            long long m; // Current memory requirement
            std::cin >> m;

            // If the new requirement is greater than the current allocated memory,
            // we need to allocate the difference.
            if (m > current_memory) {
                total_allocated_memory += (m - current_memory);
                current_memory = m; // Update current memory to the new requirement
            }
            // If the new requirement is less than the current allocated memory,
            // the process can potentially shrink its memory usage.
            // We update current_memory to reflect this potential reduction for future comparisons.
            // No additional memory is allocated in this case.
            else if (m < current_memory) {
                current_memory = m;
            }
            // If m == current_memory, no change is needed.
        }
        std::cout << total_allocated_memory << "\n";
    }
    return 0;
}
```