#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        long long current_memory = 0;
        long long total_allocated_memory = 0;
        for (int i = 0; i < n; ++i) {
            long long m;
            std::cin >> m;
            if (m > current_memory) {
                total_allocated_memory += (m - current_memory);
                current_memory = m;
            } else if (m < current_memory) {
                current_memory = m;
            }
        }
        std::cout << total_allocated_memory << "\n";
    }
    return 0;
}