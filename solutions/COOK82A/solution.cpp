#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        int barca_goals = 0, real_goals = 0;
        int malaga_goals = 0, eibar_goals = 0;

        for (int i = 0; i < 4; i++) {
            string team;
            int goals;
            cin >> team >> goals;
            if (team == "Barcelona") {
                barca_goals = goals;
            } else if (team == "RealMadrid") {
                real_goals = goals;
            } else if (team == "Malaga") {
                malaga_goals = goals;
            } else if (team == "Eibar") {
                eibar_goals = goals;
            }
        }

        // Barcelona wins if Real Madrid loses (real_goals < malaga_goals)
        // AND Barcelona wins (barca_goals > eibar_goals).
        if (real_goals < malaga_goals && barca_goals > eibar_goals) {
            cout << "Barcelona\n";
        } else {
            cout << "RealMadrid\n";
        }
    }

    return 0;
}