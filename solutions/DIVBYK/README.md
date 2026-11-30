# [Divisible by K (DIVBYK)](https://www.codechef.com/problems/DIVBYK)
- **Difficulty Rating**: 1329
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem asks us to determine if there exists a non-empty subset of a given array `A` of `N` integers such that the product of the elements in that subset is divisible by `K`. We need to output "YES" if such a subset exists, and "NO" otherwise.

**Constraints:**
*   `1 <= T <= 100` (Number of test cases)
*   `1 <= N <= 100` (Size of array A)
*   `1 <= K <= 10^9`
*   `1 <= A[i] <= 10^9`

## Intuition & Mathematical Observation

The core of the problem is to check if there's a non-empty subset product `P` such that `P % K == 0`. This condition is mathematically equivalent to `gcd(P, K) == K`.

We can approach this problem using dynamic programming or a state-space search. The key insight is that we only care about the `gcd(Product, K)` value.

Let's maintain a set, `current_gcds`, which stores all unique values of `gcd(P, K)` that can be formed by products `P` of subsets of elements processed so far.

**Initialization:**
*   Initially, `current_gcds` should contain `1`. This represents `gcd(1, K) = 1`, where `1` can be thought of as the product of an empty subset. While the problem asks for a non-empty subset, if `K=1`, `gcd(1,1)=1` immediately satisfies the condition. For `K > 1`, `1` is not `K`, so we'd need to include at least one element to potentially reach `K`.

**Iteration:**
*   We iterate through each element `val` in the input array `A`.
*   For each `val`, we want to compute the new set of reachable `gcd` values. Let this new set be `next_gcds`.
*   `next_gcds` is initially populated with all elements from `current_gcds`. These represent the `gcd` values obtained by *not* including `val` in the current subset product.
*   Then, for each `g` already present in `current_gcds` (where `g` is a `gcd(P_old, K)` for some `P_old`):
    *   We consider including `val` in the subset. The new product would be `P_old * val`.
    *   The new `gcd` value would be `gcd(P_old * val, K)`. Since `g = gcd(P_old, K)`, we can compute this new `gcd` as `std::gcd(g * val, K)`.
    *   We add this `std::gcd(g * val, K)` to `next_gcds`.
*   After processing all `g` from `current_gcds`, we update `current_gcds = next_gcds` for the next iteration.

**Termination:**
*   After iterating through all elements in `A`, if `K` is present in `current_gcds`, it means there exists a subset product `P` such that `gcd(P, K) == K`, which implies `P` is divisible by `K`. In this case, we output "YES".
*   Otherwise, if `K` is not found, no such subset product exists, and we output "NO".

**Optimization:**
*   If `K` is already found in `current_gcds` at any point during the iteration (i.e., `current_gcds.count(K)` is true), we can immediately stop processing further elements and output "YES". This is because once `K` is reachable, it will remain reachable (any multiple of `K` is also divisible by `K`).
*   The number of divisors of `K` (up to `10^9`) is relatively small. The maximum number of divisors for any integer less than `10^9` is `1152` (for `K = 735134400`). This means the size of our `std::set` will be at most `1152`, making operations on the set efficient.

**Edge Case `K=1`:**
If `K=1`, any product is divisible by `1`. The problem asks for a non-empty subset. Any single element `A[i]` from the input array forms a product `A[i]`, which is divisible by `1`. Therefore, for `K=1`, the answer is always "YES". The provided solution handles this explicitly at the beginning of the `solve` function.

## Complexity Analysis

*   **Time Complexity**:
    *   The outer loop iterates `N` times, once for each element `val` in array `A`. `N` is up to `100`.
    *   Inside the loop, we iterate through `current_gcds`. The maximum size of `current_gcds` is `D`, the maximum number of divisors of `K`. For `K < 10^9`, `D` is at most `1152`.
    *   For each `g` in `current_gcds`, we perform:
        *   `std::gcd(g * val, K)`: The `std::gcd` function takes logarithmic time with respect to its arguments. `g * val` can be up to `10^9 * 10^9 = 10^{18}`. `log(10^{18})` is approximately `60`.
        *   `next_gcds.insert(...)`: Inserting into a `std::set` takes `O(log D)` time.
    *   Copying `current_gcds` to `next_gcds` takes `O(D)` time.
    *   Therefore, the total time complexity for one test case is approximately `O(N * (D * log(max(A_i * K)) + D * log D))`.
    *   Substituting the maximum values: `N=100`, `D=1152`, `log(10^{18}) \approx 60`, `log(1152) \approx 10`.
    *   The total operations would be roughly `100 * (1152 * 60 + 1152 * 10) \approx 100 * (69120 + 11520) \approx 100 * 80640 \approx 8 \times 10^6`. This is well within typical time limits (usually `10^8` operations per second).

*   **Space Complexity**:
    *   We use `std::set<long long>` to store `current_gcds` and `next_gcds`.
    *   The maximum size of these sets is `D`, the maximum number of divisors of `K`.
    *   Therefore, the space complexity is `O(D)`.
    *   Since `D` is at most `1152`, this is a very small amount of memory.

## Solution Code

```cpp
#include <iostream> // For standard input/output operations (cin, cout)
#include <vector>   // For std::vector to store array A
#include <numeric>  // For std::gcd (Greatest Common Divisor), available in C++17
#include <set>      // For std::set to store unique reachable GCDs

// Function to solve a single test case
void solve() {
    int N;
    long long K; // K can be up to 10^9, so long long is appropriate for calculations involving it
    std::cin >> N >> K;
    std::vector<long long> A(N); // Array A elements can be up to 10^9
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    // Edge case: If K is 1, any product is divisible by 1.
    // An empty subset has product 1, which is divisible by 1.
    // The problem asks for a non-empty subset. Any single element A[i] forms a product A[i],
    // which is divisible by 1. So, for K=1, the answer is always YES.
    if (K == 1) {
        std::cout << "YES\n";
        return;
    }

    // current_gcds stores all unique possible values of gcd(P, K)
    // where P is the product of some subset of elements processed so far.
    // We initialize it with 1, representing the gcd of an empty product (1) with K.
    // gcd(1, K) = 1.
    std::set<long long> current_gcds;
    current_gcds.insert(1);

    // Iterate through each element of the array A
    for (long long val : A) {
        // Optimization: If K is already in current_gcds, it means we have found
        // a subset whose product is divisible by K. Further processing won't change
        // this fact (as any multiple of K is also divisible by K).
        if (current_gcds.count(K)) {
            break; 
        }

        // Create a temporary set for the next iteration's reachable GCDs.
        // Initialize it with all GCDs from the current iteration (representing not including 'val').
        std::set<long long> next_gcds = current_gcds; 

        // For each GCD 'g' reachable in the current iteration,
        // consider including 'val' in the subset.
        for (long long g : current_gcds) {
            // The new GCD will be gcd(g * val, K).
            // g * val can be up to 10^9 * 10^9 = 10^18, which fits in a long long.
            // K is also long long. std::gcd handles long long arguments.
            next_gcds.insert(std::gcd(g * val, K));
        }
        // Update current_gcds for the next iteration.
        current_gcds = next_gcds;
    }

    // After processing all elements, check if K itself is one of the reachable GCDs.
    // If gcd(P, K) == K, it means P is divisible by K.
    if (current_gcds.count(K)) {
        std::cout << "YES\n";
    } else {
        std::cout << "NO\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This is a common practice in competitive programming.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T; // Number of test cases
    std::cin >> T;
    while (T--) {
        solve(); // Solve each test case
    }

    return 0;
}
```