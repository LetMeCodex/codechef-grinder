#include <iostream>
#include <cmath>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    int t;
    std::cin >> t;
    while (t--) {
        long long x, h;
        std::cin >> x >> h;

        long long turns = 0;
        long long damage_dealt = 0;
        long long half_x = x / 2;

        // First five turns with halved attack
        for (int i = 0; i < 5; ++i) {
            if (damage_dealt >= h) {
                break;
            }
            damage_dealt += half_x;
            turns++;
        }

        // If opponent is not defeated yet, continue with full attack
        if (damage_dealt < h) {
            long long remaining_health = h - damage_dealt;
            // Calculate turns needed for remaining health with full attack
            // ceil(remaining_health / x)
            turns += (remaining_health + x - 1) / x;
        }
        
        std::cout << turns << "\n";
    }
    return 0;
}