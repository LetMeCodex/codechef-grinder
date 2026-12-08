#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    int rightTrianglesCount = 0;

    while (n--) {
        long long x1, y1, x2, y2, x3, y3;
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;

        // Calculate squared lengths of the three sides
        // Side A: between (x1, y1) and (x2, y2)
        long long d1 = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
        // Side B: between (x2, y2) and (x3, y3)
        long long d2 = (x2 - x3) * (x2 - x3) + (y2 - y3) * (y2 - y3);
        // Side C: between (x3, y3) and (x1, y1)
        long long d3 = (x3 - x1) * (x3 - x1) + (y3 - y1) * (y3 - y1);

        // Check Pythagoras theorem (d1 + d2 == d3 or d2 + d3 == d1 or d3 + d1 == d2)
        if (d1 + d2 == d3 || d2 + d3 == d1 || d3 + d1 == d2) {
            rightTrianglesCount++;
        }
    }

    cout << rightTrianglesCount << "\n";

    return 0;
}