# [Chef and Proportion (CHEFCBA)](https://www.codechef.com/problems/CHEFCBA)
- **Difficulty Rating**: 1122
- **Solved in**: 1 attempt(s)

## Problem Summary
Given four integers $a, b, c, d$, determine if it's possible to arrange them in a proportion of the form $x : y = z : w$, where $x, y, z, w$ are a permutation of $a, b, c, d$.

## Intuition & Mathematical Observation

The core of the problem lies in understanding what a proportion means mathematically. A proportion $x : y = z : w$ can be rewritten as a fraction equality:
$\frac{x}{y} = \frac{z}{w}$

To avoid issues with division by zero and to work with integers, we can cross-multiply this equation:
$x \times w = y \times z$

This cross-multiplication form is crucial because it allows us to check for proportions using only multiplication, which is safe even if some of the numbers are zero.

We are given four numbers, and we need to see if any permutation of these four numbers can satisfy the condition $x \times w = y \times z$. Since there are only four numbers, the total number of permutations is $4! = 24$. For each permutation $(p_1, p_2, p_3, p_4)$, we need to check if any of the following arrangements form a proportion:
1. $p_1 : p_2 = p_3 : p_4 \implies p_1 \times p_4 = p_2 \times p_3$
2. $p_1 : p_2 = p_4 : p_3 \implies p_1 \times p_3 = p_2 \times p_4$
3. $p_1 : p_3 = p_2 : p_4 \implies p_1 \times p_4 = p_3 \times p_2$ (Same as 1)
4. $p_1 : p_3 = p_4 : p_2 \implies p_1 \times p_2 = p_3 \times p_4$
5. $p_1 : p_4 = p_2 : p_3 \implies p_1 \times p_3 = p_4 \times p_2$ (Same as 2)
6. $p_1 : p_4 = p_3 : p_2 \implies p_1 \times p_2 = p_4 \times p_3$ (Same as 4)

Notice that many of these are redundant. A more systematic approach is to consider all possible pairings for the first two terms ($x, y$) and then check the remaining two terms ($z, w$).

Let the four numbers be $n_1, n_2, n_3, n_4$. We can iterate through all permutations of these numbers. For each permutation $(p_1, p_2, p_3, p_4)$, we can check the following potential proportions:
- $p_1 : p_2 = p_3 : p_4 \implies p_1 \times p_4 = p_2 \times p_3$
- $p_1 : p_2 = p_4 : p_3 \implies p_1 \times p_3 = p_2 \times p_4$

If any of these conditions hold true for any permutation, then it's possible to form a proportion.

The provided solution uses `std::next_permutation` to iterate through all permutations of the input numbers. For each permutation, it checks a fixed set of proportion possibilities. The `check_proportion` function handles the cross-multiplication and also guards against division by zero, although in the cross-multiplication form, division by zero is not an issue. The explicit check for `y == 0 || w == 0` in `check_proportion` is technically not needed for the cross-multiplication logic but is good practice if one were to directly compute ratios. However, since the problem statement implies forming a proportion $x:y=z:w$, it's reasonable to assume that $y$ and $w$ should not be zero for a well-defined ratio. The provided code's `check_proportion` function correctly implements $x \times w == y \times z$.

The code iterates through permutations and for each permutation `nums`, it checks:
- `nums[0] : nums[1] = nums[2] : nums[3]`
- `nums[0] : nums[1] = nums[3] : nums[2]`
- `nums[0] : nums[2] = nums[1] : nums[3]`
- `nums[0] : nums[2] = nums[3] : nums[1]`
- `nums[0] : nums[3] = nums[1] : nums[2]`
- `nums[0] : nums[3] = nums[2] : nums[1]`

This covers all distinct ways to form a proportion where `nums[0]` is the first term. Since `next_permutation` generates all permutations, and for each permutation, we check all possible assignments of the remaining three numbers to the second, third, and fourth positions in a way that covers all distinct proportion structures, this approach is exhaustive.

## Complexity Analysis

- **Time Complexity**: $O(N! \times K)$, where $N$ is the number of elements (which is fixed at 4 for this problem) and $K$ is the number of checks performed per permutation.
    - Generating all permutations of 4 elements takes $O(4!)$ time.
    - For each permutation, we perform a constant number of checks (6 in the provided code).
    - Therefore, the total time complexity is $O(4! \times 6)$, which is a constant time complexity. We can denote this as $O(1)$ because the input size is fixed at 4.

- **Space Complexity**: $O(N)$, where $N$ is the number of elements.
    - We store the four numbers in a `std::vector`, which takes $O(4)$ space.
    - The `std::next_permutation` algorithm typically uses a small amount of auxiliary space.
    - Therefore, the space complexity is $O(1)$ as the input size is fixed.

## Solution Code

```cpp
#include <bits/stdc++.h>

using namespace std;

// Function to check if x:y = z:w holds true using cross-multiplication.
// This avoids division by zero issues.
bool check_proportion(long long x, long long y, long long z, long long w) {
    // The condition for proportion x:y = z:w is x*w = y*z.
    // We don't need to explicitly check for y=0 or w=0 here
    // because the cross-multiplication handles it correctly.
    // If y=0, then y*z = 0. For the proportion to hold, x*w must also be 0.
    // This implies either x=0 or w=0 (or both).
    // If w=0, then x*w = 0. For the proportion to hold, y*z must also be 0.
    // This implies either y=0 or z=0 (or both).
    return x * w == y * z;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long long a, b, c, d;
    cin >> a >> b >> c >> d;

    vector<long long> nums = {a, b, c, d};
    // Sorting is not strictly necessary for correctness with next_permutation,
    // but it ensures that next_permutation starts from the lexicographically smallest permutation.
    sort(nums.begin(), nums.end());

    bool possible = false;

    // Iterate through all permutations of the four numbers.
    // For each permutation (p1, p2, p3, p4), we check if any of the following
    // arrangements form a valid proportion:
    // 1. p1 : p2 = p3 : p4  => p1*p4 = p2*p3
    // 2. p1 : p2 = p4 : p3  => p1*p3 = p2*p4
    // 3. p1 : p3 = p2 : p4  => p1*p4 = p3*p2 (Same as 1)
    // 4. p1 : p3 = p4 : p2  => p1*p2 = p3*p4
    // 5. p1 : p4 = p2 : p3  => p1*p3 = p4*p2 (Same as 2)
    // 6. p1 : p4 = p3 : p2  => p1*p2 = p4*p3 (Same as 4)
    //
    // The code checks a subset of these that is sufficient to cover all distinct proportion structures
    // by fixing the first element and permuting the rest for the second, third, and fourth terms.
    // The `do-while` loop with `next_permutation` ensures we cover all 24 permutations.
    // For each permutation `nums`, we check the following:
    // - nums[0] : nums[1] = nums[2] : nums[3]
    // - nums[0] : nums[1] = nums[3] : nums[2]
    // - nums[0] : nums[2] = nums[1] : nums[3]
    // - nums[0] : nums[2] = nums[3] : nums[1]
    // - nums[0] : nums[3] = nums[1] : nums[2]
    // - nums[0] : nums[3] = nums[2] : nums[1]
    // These checks cover all distinct ways to form a proportion where nums[0] is the first term.
    // Since `next_permutation` iterates through all possible assignments of nums[0] to the first position,
    // this exhaustive check guarantees finding a solution if one exists.

    do {
        // Check p1 : p2 = p3 : p4
        if (check_proportion(nums[0], nums[1], nums[2], nums[3])) {
            possible = true;
            break;
        }
        // Check p1 : p2 = p4 : p3
        if (check_proportion(nums[0], nums[1], nums[3], nums[2])) {
            possible = true;
            break;
        }
        // Check p1 : p3 = p2 : p4
        if (check_proportion(nums[0], nums[2], nums[1], nums[3])) {
            possible = true;
            break;
        }
        // Check p1 : p3 = p4 : p2
        if (check_proportion(nums[0], nums[2], nums[3], nums[1])) {
            possible = true;
            break;
        }
        // Check p1 : p4 = p2 : p3
        if (check_proportion(nums[0], nums[3], nums[1], nums[2])) {
            possible = true;
            break;
        }
        // Check p1 : p4 = p3 : p2
        if (check_proportion(nums[0], nums[3], nums[2], nums[1])) {
            possible = true;
            break;
        }
    } while (next_permutation(nums.begin(), nums.end()));

    if (possible) {
        cout << "Possible\n";
    } else {
        cout << "Impossible\n";
    }

    return 0;
}
```