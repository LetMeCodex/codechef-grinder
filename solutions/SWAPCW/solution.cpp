#include <iostream> // Required for std::cin, std::cout
#include <string>   // Required for std::string
#include <algorithm> // Required for std::sort, std::min, std::max

// Function to solve a single test case
void solve() {
    int n;
    std::cin >> n; // Read the length of the string
    std::string s;
    std::cin >> s; // Read the string

    // Create a sorted version of the input string
    std::string sorted_s = s;
    std::sort(sorted_s.begin(), sorted_s.end());

    bool possible = true; // Flag to track if sorting is possible

    // Iterate through the first half of the string (0-indexed)
    // For each index `i`, we consider the pair of characters (s[i], s[n-1-i])
    // These are the characters at symmetric positions from the front and back.
    // The problem states that we can swap s[i] and s[n-1-i] (using 1-indexed i, S_i and S_{N+1-i}).
    // This means the set of characters {s[i], s[n-1-i]} can be arranged in any order.
    // To achieve the sorted string, the set of characters {s[i], s[n-1-i]}
    // must be identical to the set of characters {sorted_s[i], sorted_s[n-1-i]}.
    // Since sorted_s is sorted, we know sorted_s[i] <= sorted_s[n-1-i].
    // Therefore, we must have:
    // min(s[i], s[n-1-i]) == sorted_s[i]
    // max(s[i], s[n-1-i]) == sorted_s[n-1-i]
    for (int i = 0; i < n / 2; ++i) {
        char char1 = s[i];
        char char2 = s[n - 1 - i];

        char min_char_original = std::min(char1, char2);
        char max_char_original = std::max(char1, char2);

        char min_char_target = sorted_s[i];
        char max_char_target = sorted_s[n - 1 - i];

        // If the character sets do not match, it's impossible to sort
        if (min_char_original != min_char_target || max_char_original != max_char_target) {
            possible = false;
            break; // No need to check further
        }
    }

    // If N is odd, there is a middle character s[n/2] (0-indexed).
    // This character is symmetric to itself (i.e., S_{(N+1)/2} swaps with S_{(N+1)/2}).
    // Thus, it cannot be moved or changed.
    // Its value must already be equal to the middle character of the sorted string.
    // The loop above only checks pairs, so this middle character needs a separate check.
    if (n % 2 == 1) {
        if (s[n / 2] != sorted_s[n / 2]) {
            possible = false;
        }
    }

    // Print the result based on the 'possible' flag
    if (possible) {
        std::cout << "YES\n";
    } else {
        std::cout << "NO\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // std::ios_base::sync_with_stdio(false) unties C++ streams from C standard streams.
    // std::cin.tie(NULL) prevents std::cout from flushing before std::cin reads input.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t;
    std::cin >> t; // Read the number of test cases
    while (t--) {
        solve(); // Solve each test case
    }

    return 0; // Indicate successful execution
}