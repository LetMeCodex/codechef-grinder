#include <iostream> // For std::cin, std::cout
#include <string>   // For std::string
#include <set>      // For std::set

// Using namespace std; is common in competitive programming to reduce verbosity.
using namespace std;

void solve() {
    string s; // Declare a string variable to store the input string.
    cin >> s; // Read the input string S.

    // Use a set of integers to store unique 2-letter codes.
    // Each 2-letter code "XY" can be uniquely represented as an integer:
    // (X - 'A') * 26 + (Y - 'A').
    // This avoids the overhead of std::string objects (memory allocation, copying)
    // and string comparisons, making insertions much faster.
    set<int> distinct_codes_int;

    // Iterate through the string to extract all possible 2-letter contiguous substrings.
    // The loop runs from index 0 up to s.length() - 2.
    // This ensures that s[i] and s[i+1] are always valid characters.
    for (int i = 0; i < s.length() - 1; ++i) {
        // Get the two characters forming the country code.
        char char1 = s[i];
        char char2 = s[i+1];

        // Encode the two characters into a single integer.
        // 'A' corresponds to 0, 'B' to 1, ..., 'Z' to 25.
        // The first character contributes (char1 - 'A') * 26 to its value,
        // and the second character contributes (char2 - 'A').
        // This creates a unique integer for each possible 2-letter combination.
        int code = (char1 - 'A') * 26 + (char2 - 'A');
        
        // Insert the integer code into the set.
        // std::set automatically handles uniqueness and keeps elements sorted.
        distinct_codes_int.insert(code);
    }

    // The size of the set gives the total number of distinct 2-letter codes found.
    cout << distinct_codes_int.size() << "\n"; // Print the result followed by a newline.
}

int main() {
    // Optimize C++ standard streams for faster input/output operations.
    // ios_base::sync_with_stdio(false) unties C++ streams from C standard streams.
    // cin.tie(NULL) prevents cin from flushing cout before each input operation.
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t; // Variable to store the number of test cases.
    cin >> t; // Read the number of test cases.
    while (t--) { // Loop through each test case.
        solve(); // Call the solve function for the current test case.
    }

    return 0; // Indicate successful program execution.
}