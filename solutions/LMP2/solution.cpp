#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::string s;
        std::cin >> s;

        std::map<char, int> counts;
        for (char c : s) {
            counts[c]++;
        }

        bool possible = true;
        for (auto const& [key, val] : counts) {
            // If a character appears more than twice, it's impossible.
            // Consider a character 'c' appearing 3 times.
            // Let their positions be p1, p2, p3 with p1 < p2 < p3.
            // We need (p2 - p1) to be odd, (p3 - p2) to be odd, and (p3 - p1) to be odd.
            // If (p2 - p1) is odd and (p3 - p2) is odd, then (p3 - p1) = (p3 - p2) + (p2 - p1) is even.
            // This violates the condition.
            //
            // If a character appears exactly twice, say at positions p1 and p2 (p1 < p2).
            // We need (p2 - p1) to be odd. This is always possible by placing them at indices
            // with different parity. For example, index 0 and index 1.
            //
            // If a character appears once, there are no pairs, so the condition is vacuously true.
            if (val > 2) {
                possible = false;
                break;
            }
        }

        if (possible) {
            std::cout << "YES\n";
        } else {
            std::cout << "NO\n";
        }
    }
    return 0;
}