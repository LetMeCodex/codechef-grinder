#include <iostream>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    long long G, R, T;
    if (std::cin >> G >> R >> T) {
        long long cycle_length = G + R;
        long long time_in_cycle = T % cycle_length;
        
        // If time_in_cycle is in the range [0, G), it's GREEN.
        // Otherwise (if time_in_cycle is in the range [G, G+R)), it's RED.
        if (time_in_cycle < G) {
            std::cout << "GREEN\n";
        } else {
            std::cout << "RED\n";
        }
    }
    
    return 0;
}