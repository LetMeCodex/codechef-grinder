#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    vector<vector<int>> a(n, vector<int>(n, 0));
    int current = 1;
    
    // Fill the matrix diagonal by diagonal
    // First, fill diagonals starting from the first row (col = 0 to n-1)
    for (int start_col = 0; start_col < n; ++start_col) {
        int r = 0, c = start_col;
        while (r < n && c >= 0 && c < n) {
            a[r][c] = current++;
            r++;
            c--;
        }
    }
    
    // Then, fill diagonals starting from the first column (row = 1 to n-1)
    for (int start_row = 1; start_row < n; ++start_row) {
        int r = start_row, c = n - 1;
        while (r < n && c >= 0 && c < n) {
            a[r][c] = current++;
            r++;
            c--;
        }
    }
    
    // Print the matrix
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << a[i][j] << (j == n - 1 ? "" : " ");
        }
        cout << "\n";
    }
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