#include <iostream>  // For std::cin
#include <cstdio>    // For printf
#include <algorithm> // For std::max

// It's good practice to qualify names with std:: or use 'using namespace std;'
// For competitive programming, 'using namespace std;' is common.
// However, for minimal includes and to avoid potential name clashes,
// we'll explicitly use std:: for cin and max, and printf for output.

void solve() {
    int X, Y;
    std::cin >> X >> Y; // Read X and Y

    int sum_of_first_two = X + Y;

    // Calculate the number of winning outcomes for the third person.
    // The third person wins if their roll Z is strictly greater than sum_of_first_two.
    // Possible rolls for Z are 1, 2, 3, 4, 5, 6.
    // We need to count Z in [1, 6] such that Z > sum_of_first_two.
    // This is equivalent to counting integers Z in the range [sum_of_first_two + 1, 6].
    // The number of such integers is 6 - (sum_of_first_two + 1) + 1, which simplifies to 6 - sum_of_first_two.
    // If this count is negative (i.e., sum_of_first_two is 6 or more), it means no Z in [1, 6] can satisfy the condition.
    // So, we take the maximum of 0 and (6 - sum_of_first_two).
    int winning_outcomes_count = std::max(0, 6 - sum_of_first_two);

    // The total number of possible outcomes for the third die is 6.
    // Each outcome has a probability of 1/6.
    double probability = static_cast<double>(winning_outcomes_count) / 6.0;

    // Output the probability with required precision using printf.
    // "%.6f" formats a double to 6 decimal places. "\n" adds a newline.
    printf("%.6f\n", probability);
}

int main() {
    // Fast I/O for std::cin. This unties cin from cout and disables synchronization with C stdio.
    // Note: This only affects std::cin and std::cout, not printf.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T;
    std::cin >> T; // Read the number of test cases
    while (T--) {
        solve(); // Solve each test case
    }

    return 0;
}