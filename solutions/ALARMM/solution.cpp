#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    int t;
    std::cin >> t;
    while (t--) {
        int n, k;
        std::cin >> n >> k;
        std::string s;
        std::cin >> s;

        int alarms = 0;
        int i = 0;
        while (i < n) {
            if (s[i] == '1') {
                alarms++;
                // Place an alarm at room i+1.
                // This alarm protects rooms from max(1, (i+1)-K) to (i+1).
                // In 0-based indexing, this is from max(0, i-K) to i.
                // We need to find the next dangerous room that is NOT protected.
                // The current alarm protects up to room i.
                // The next room to check is i + K + 1.
                i += k + 1;
            } else {
                i++;
            }
        }
        std::cout << alarms << "\n";
    }
    return 0;
}