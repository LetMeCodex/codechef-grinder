#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t = 1;
    // If there are multiple test cases, read t. The problem description says 
    // "The first and only line of input contains 2 integers - R and B", which typically
    // implies a single test case per run unless specified otherwise, but standard
    // competitive programming templates often check if `t` needs a loop. 
    // Here, since it says "The first and only line", there is only 1 test case.
    // However, to be safe against standard CodeChef platforms where hidden multiple 
    // test cases might exist, we can check if `cin >> R >> B` is in a loop or just once. 
    // Re-reading: "The first and only line of input contains 2 integers - R and B."
    // This strictly means 1 test case per file.
    
    long long R, B;
    if (cin >> R >> B) {
        if (R <= B * 6) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }
    
    return 0;
}