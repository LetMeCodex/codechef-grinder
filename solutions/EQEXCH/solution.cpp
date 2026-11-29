#include <iostream> // Required for std::cin, std::cout
#include <algorithm> // Required for std::min, std::max

// Function to solve a single test case
void solve() {
    int N; // Number of trades
    int K; // Total number of stones the shop can hold (int is sufficient as K <= 1000)
    std::cin >> N >> K;
    
    // current_sum tracks S_j = sum(A_1 to A_j)
    // min_prefix_sum tracks min(S_0, S_1, ..., S_N)
    // max_prefix_sum tracks max(S_0, S_1, ..., S_N)
    // Initialize with S_0 = 0. All these can be int as max value is 100*100 = 10000.
    int current_sum = 0;
    int min_prefix_sum = 0; 
    int max_prefix_sum = 0;
    
    // Iterate through each customer's trade parameter A_i
    for (int i = 0; i < N; ++i) {
        int A_i;
        std::cin >> A_i;
        current_sum += A_i; // Update current prefix sum
        
        // Update minimum and maximum prefix sums encountered so far
        min_prefix_sum = std::min(min_prefix_sum, current_sum);
        max_prefix_sum = std::max(max_prefix_sum, current_sum);
    }
    
    // We need to find an initial number of red stones X (0 <= X <= K)
    // such that 0 <= X + S_j <= K for all j from 0 to N.
    //
    // From X + S_j >= 0, we get X >= -S_j.
    // This must hold for all S_j, so X >= max(-S_j) = -min(S_j).
    // So, X must be at least -min_prefix_sum.
    int lower_bound_for_X_from_red_non_negative = -min_prefix_sum;
    
    // From X + S_j <= K, we get X <= K - S_j.
    // This must hold for all S_j, so X <= min(K - S_j) = K - max(S_j).
    // So, X must be at most K - max_prefix_sum.
    int upper_bound_for_X_from_blue_non_negative = K - max_prefix_sum;
    
    // Additionally, X itself must be between 0 and K (inclusive).
    // Combining all conditions:
    // X >= 0
    // X <= K
    // X >= lower_bound_for_X_from_red_non_negative
    // X <= upper_bound_for_X_from_blue_non_negative
    
    // The effective minimum X required is the maximum of 0 and lower_bound_for_X_from_red_non_negative.
    int required_min_X = std::max(0, lower_bound_for_X_from_red_non_negative); // Changed 0LL to 0
    
    // The effective maximum X allowed is the minimum of K and upper_bound_for_X_from_blue_non_negative.
    int required_max_X = std::min(K, upper_bound_for_X_from_blue_non_negative);
    
    // If the required minimum X is less than or equal to the required maximum X,
    // then there exists at least one valid integer X.
    if (required_min_X <= required_max_X) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    int T; // Number of test cases
    std::cin >> T;
    while (T--) {
        solve(); // Solve each test case
    }
    
    return 0;
}