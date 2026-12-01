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