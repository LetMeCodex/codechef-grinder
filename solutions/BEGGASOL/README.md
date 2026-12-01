# [Gasoline Introduction (BEGGASOL)](https://www.codechef.com/problems/BEGGASOL)
- **Difficulty Rating**: 1263
- **Solved in**: 1 attempt(s)

## Problem Summary

The problem describes a scenario where you are on a circular road with $N$ cars, each possessing a certain amount of gasoline $F_i$. You start at car 1 with its gasoline $F_1$. To move from car $i$ to car $i+1$ (or car $N$ to car $1$), you must spend 1 unit of gasoline and travel 1 unit of distance. When you pass car $i+1$, you can steal all its gasoline $F_{i+1}$. The goal is to determine the maximum total clockwise distance you can travel. If you run out of gasoline, you stop immediately. After passing all possible cars, any remaining gasoline can be used to travel further.

## Intuition & Mathematical Observation

The problem asks us to maximize the total clockwise distance traveled. Each unit of distance costs 1 unit of gasoline. This implies that to maximize distance, we should maximize the total amount of gasoline we collect and utilize.

Let's trace the journey:
1.  We start at car 1 with $F_1$ units of gasoline. Let's call this `current_fuel`.
2.  We want to travel to car 2. This journey covers 1 unit of distance and costs 1 unit of fuel.
    *   If `current_fuel` is 0, we cannot move, so we stop.
    *   Otherwise, we spend 1 fuel (`current_fuel--`) and travel 1 unit of distance (`total_distance++`).
    *   Upon reaching car 2, we steal its fuel $F_2$ (`current_fuel += F_2`).
3.  We repeat this process for car 3, car 4, and so on, up to car $N$.
    *   For each car $i$ (from 2 to $N$), we attempt to travel 1 unit of distance to reach it.
    *   If we have fuel, we spend 1 unit, increment `total_distance`, and then collect $F_i$.
    *   If we run out of fuel before reaching the next car, we stop.

This strategy is greedy and optimal because:
*   Every unit of distance costs exactly 1 unit of fuel. There's no way to travel "cheaper".
*   Collecting fuel from a car is always beneficial, as it increases our `current_fuel` and thus our potential to travel further. There's no reason to skip collecting fuel.
*   The problem specifies a clockwise journey from car 1 to car $N$, and then any remaining fuel is used. It doesn't imply looping back to car 1 after car $N$ or making choices about which car to visit next. It's a linear progression.

Therefore, the algorithm is straightforward:
1.  Initialize `current_fuel` with $F_1$ and `total_distance` to 0.
2.  Iterate from car 2 (index 1 in a 0-indexed array) up to car $N$ (index $N-1$).
    *   In each step, check if `current_fuel` is greater than 0. If it's 0, we cannot move, so `break` the loop.
    *   Decrement `current_fuel` by 1 (for traveling 1 unit of distance).
    *   Increment `total_distance` by 1.
    *   Add the fuel $F_i$ from the current car to `current_fuel`.
3.  After the loop finishes (either all cars visited or ran out of fuel), add any remaining `current_fuel` to `total_distance`. This represents the final distance traveled using the leftover fuel.
4.  Print `total_distance`.

Given the constraints ($N \le 100$, $F_i \le 100$), the maximum possible `current_fuel` would be $F_1 + \sum_{i=2}^N F_i - (N-1)$ (if we reach all cars). In the worst case, $100 + 99 \times 100 - 99 \approx 10000$. The maximum `total_distance` would be approximately $N-1 + 10000 \approx 10100$. These values fit comfortably within a `long long` integer type, though even `int` would suffice in C++ (typically up to $2 \times 10^9$). Using `long long` is a safe practice in competitive programming to prevent overflow.

## Complexity Analysis

*   **Time Complexity**:
    *   Reading `N`: $O(1)$
    *   Reading $N$ fuel values into a vector: $O(N)$
    *   The main loop iterates at most $N-1$ times (from car 2 to car $N$). Each iteration involves a few constant-time operations (comparison, decrement, increment, addition). Thus, the loop takes $O(N)$ time.
    *   Final addition and printing: $O(1)$
    *   Overall, for a single test case, the time complexity is dominated by reading the input and the loop, resulting in $O(N)$.
    *   Since there are $T$ test cases, the total time complexity is $O(T \cdot N)$.

*   **Space Complexity**:
    *   Storing the $N$ fuel values in the `std::vector<long long> f`: $O(N)$
    *   Other variables (`N`, `current_fuel`, `total_distance`, loop counter `i`) use a constant amount of space: $O(1)$.
    *   Therefore, the total space complexity for a single test case is $O(N)$.

## Solution Code

```cpp
#include <iostream> // Required for std::cin, std::cout
#include <vector>   // Required for std::vector

// Function to solve a single test case
void solve() {
    int N;
    std::cin >> N; // Read the number of cars

    // Create a vector to store fuel amounts for N cars.
    // Using long long for f_i elements is a safe choice, though int would suffice given constraints (f_i <= 100).
    // The current_fuel and total_distance variables will definitely be long long to handle sums.
    std::vector<long long> f(N); 
    for (int i = 0; i < N; ++i) {
        std::cin >> f[i]; // Read fuel for each car
    }

    // Initialize current fuel with car 1's fuel (f[0])
    long long current_fuel = f[0];
    // Initialize total distance traveled to 0
    long long total_distance = 0;

    // Iterate through cars 2 to N (which are at indices 1 to N-1 in the 0-indexed vector f)
    // Each iteration represents traveling 1 unit of distance to reach the next car.
    for (int i = 1; i < N; ++i) {
        // Check if we have enough fuel to reach the next car.
        // If current_fuel is 0, we cannot travel any further.
        if (current_fuel == 0) {
            break; // Stop the journey
        }
        
        // Spend 1 unit of gasoline to travel 1 unit of distance to the next car.
        current_fuel--;
        total_distance++; // Increment total distance traveled
        
        // Upon passing the car at index i (car i+1), steal its gasoline.
        // This happens even if current_fuel became 0 after spending 1 unit.
        current_fuel += f[i];
    }

    // After potentially passing all cars (or stopping early due to lack of fuel),
    // use any remaining fuel to travel further until it runs out.
    total_distance += current_fuel;

    // Print the total clockwise distance traveled
    std::cout << total_distance << "\n";
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This is a common competitive programming optimization.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T; // Read the number of test cases
    while (T--) {
        solve(); // Solve each test case
    }

    return 0; // Indicate successful execution
}

```