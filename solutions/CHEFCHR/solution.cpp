#include <iostream> // Required for std::cin, std::cout
#include <string>   // Required for std::string
#include <vector>   // Required for std::vector

// Function to check if a window contains 'c', 'h', 'e', 'f' exactly once.
// It takes a constant reference to the frequency vector to avoid copying
// and ensure it's not modified within the function.
bool check_chef(const std::vector<int>& freq) {
    // The characters 'c', 'h', 'e', 'f' must each appear exactly once.
    // Their counts in the frequency array must be 1.
    return freq['c' - 'a'] == 1 &&
           freq['h' - 'a'] == 1 &&
           freq['e' - 'a'] == 1 &&
           freq['f' - 'a'] == 1;
}

// Function to solve a single test case
void solve() {
    std::string s;
    std::cin >> s; // Read the input string

    int n = s.length(); // Get the length of the string

    // If the string is shorter than 4 characters, it's impossible to form "chef"
    // from a contiguous 4-character substring.
    if (n < 4) {
        std::cout << "normal\n";
        return;
    }

    int lovely_count = 0; // Counter for the number of "lovely" substrings found
    std::vector<int> freq(26, 0); // Frequency array for lowercase English letters ('a' through 'z')

    // Initialize the frequency counts for the first window (s[0] to s[3])
    for (int i = 0; i < 4; ++i) {
        freq[s[i] - 'a']++; // Increment count for the character
    }

    // Check if the first window is a "lovely" substring
    if (check_chef(freq)) {
        lovely_count++;
    }

    // Slide the window through the rest of the string
    // The loop iterates from the second window (starting at index 1) up to the last possible window.
    // The last window starts at index n-4 (s[n-4] to s[n-1]).
    for (int i = 1; i <= n - 4; ++i) {
        // Character s[i-1] is leaving the window, so decrement its count
        freq[s[i-1] - 'a']--;
        // Character s[i+3] is entering the window, so increment its count
        freq[s[i+3] - 'a']++;

        // Check if the current window (s[i] to s[i+3]) is a "lovely" substring
        if (check_chef(freq)) {
            lovely_count++;
        }
    }

    // Output the result based on the total count of "lovely" substrings
    if (lovely_count > 0) {
        std::cout << "lovely " << lovely_count << "\n";
    } else {
        std::cout << "normal\n";
    }
}

int main() {
    // Optimize C++ standard streams for faster input/output.
    // std::ios_base::sync_with_stdio(false) unties C++ streams from C standard streams.
    // std::cin.tie(NULL) prevents std::cout from flushing before each std::cin operation.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t; // Variable to store the number of test cases
    std::cin >> t; // Read the number of test cases
    while (t--) { // Loop through each test case
        solve(); // Call the solve function for the current test case
    }

    return 0; // Indicate successful execution
}