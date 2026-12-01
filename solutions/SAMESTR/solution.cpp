#include <iostream>
#include <string>
#include <vector>
#include <numeric> // Not strictly needed, but good practice for sums

void solve() {
    int n;
    std::cin >> n;
    std::string s;
    std::cin >> s;

    int ones = 0;
    for (char c : s) {
        if (c == '1') {
            ones++;
        }
    }
    int zeros = n - ones;

    int count = 0;
    for (int k = 1; k <= n; ++k) {
        bool possible_to_make_zeros = false;
        // Condition to make all characters '0':
        // 1. We must choose at least 'ones' elements (the '1's to flip).
        // 2. The total number of flips 'k' must have the same parity as 'ones'
        //    (the number of elements that need an odd number of flips).
        if (k >= ones && (k % 2 == ones % 2)) {
            possible_to_make_zeros = true;
        }

        bool possible_to_make_ones = false;
        // Condition to make all characters '1':
        // 1. We must choose at least 'zeros' elements (the '0's to flip).
        // 2. The total number of flips 'k' must have the same parity as 'zeros'
        //    (the number of elements that need an odd number of flips).
        if (k >= zeros && (k % 2 == zeros % 2)) {
            possible_to_make_ones = true;
        }

        if (possible_to_make_zeros || possible_to_make_ones) {
            count++;
        }
    }
    std::cout << count << "\n";
}

int main() {
    // Optimize C++ standard streams for competitive programming
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t;
    std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}