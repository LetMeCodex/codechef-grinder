#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    int T;
    std::cin >> T;
    while (T--) {
        std::string A, B;
        std::cin >> A >> B;
        int n = A.length();
        int count_a_1 = 0;
        int count_b_1 = 0;
        for (char c : A) {
            if (c == '1') {
                count_a_1++;
            }
        }
        for (char c : B) {
            if (c == '1') {
                count_b_1++;
            }
        }

        int count_a_0 = n - count_a_1;
        int count_b_0 = n - count_b_1;

        // To maximize the XOR sum, we want to maximize the number of positions
        // where the bits are different. This happens when we pair a '1' from one
        // string with a '0' from the other.
        //
        // We can pair min(count_a_1, count_b_0) '1's from A with '0's from B.
        // We can pair min(count_a_0, count_b_1) '0's from A with '1's from B.
        //
        // The total number of '1's in the XOR result will be the sum of these two.
        int max_ones = std::min(count_a_1, count_b_0) + std::min(count_a_0, count_b_1);

        // The result is a binary string of length N.
        // The maximum XOR value will have 'max_ones' number of '1's
        // and (n - max_ones) number of '0's.
        // To represent the maximum XOR value, we construct a binary string
        // with 'max_ones' '1's followed by (n - max_ones) '0's.
        // This is because in binary representation, '1's at higher positions
        // contribute more to the value.
        std::string result = "";
        for (int i = 0; i < max_ones; ++i) {
            result += '1';
        }
        for (int i = 0; i < n - max_ones; ++i) {
            result += '0';
        }
        std::cout << result << std::endl;
    }
    return 0;
}