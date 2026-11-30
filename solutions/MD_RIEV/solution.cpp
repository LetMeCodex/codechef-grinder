#include <iostream> // Required for standard input/output operations

int main() {
    // Optimize C++ standard streams for faster input/output.
    // This is a common practice in competitive programming.
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int T; // Variable to store the number of test cases
    std::cin >> T; // Read the number of test cases from input

    // Loop through each test case
    while (T--) {
        int N; // Variable to store the input integer N for the current test case
        std::cin >> N; // Read N from input

        // Apply the derived number theory property:
        // The only palindromic prime number with an even number of digits is 11.
        //
        // The first few palindromic primes are:
        // 1st: 2 (1 digit, odd)
        // 2nd: 3 (1 digit, odd)
        // 3rd: 5 (1 digit, odd)
        // 4th: 7 (1 digit, odd)
        // 5th: 11 (2 digits, even)
        //
        // If N is less than 5, the number 11 is not among the first N palindromic primes.
        // In this scenario, all N palindromic primes considered will have an odd number of digits.
        // So, the count of even-digit palindromic primes is 0, and odd-digit is N.
        if (N < 5) {
            std::cout << 0 << " " << N << "\n";
        } 
        // If N is 5 or greater, the number 11 is included in the first N palindromic primes.
        // Since 11 is the only even-digit palindromic prime, there will be exactly 1 even-digit one.
        // The remaining N-1 palindromic primes must all have an odd number of digits.
        else {
            std::cout << 1 << " " << N - 1 << "\n";
        }
    }

    return 0; // Indicate successful program execution
}