#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long H, X, Y1, Y2, K;
    cin >> H >> X >> Y1 >> Y2 >> K;

    // 1. Calculate hits needed using the gun
    // Hits = ceil(H / X)
    long long gun_hits = (H + X - 1) / X;

    // 2. Calculate hits needed using the laser
    // The laser does Y1 damage for up to K hits, then Y2 damage.
    long long max_initial_damage = K * Y1;
    long long laser_hits = 0;

    if (H <= max_initial_damage) {
        // Boss can be defeated entirely within the first K hits using Y1 damage each.
        // Hits = ceil(H / Y1)
        laser_hits = (H + Y1 - 1) / Y1;
    } else {
        // Boss requires more than K hits.
        // First K hits deal (K * Y1) total damage.
        // Remaining health to be dealt by Y2 damage per hit:
        long long remaining_health = H - max_initial_damage;
        long long remaining_hits = (remaining_health + Y2 - 1) / Y2;
        laser_hits = K + remaining_hits;
    }

    // The minimum hits required is the minimum between gun and laser
    cout << min(gun_hits, laser_hits) << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}