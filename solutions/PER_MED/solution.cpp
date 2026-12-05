#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    vector<int> p(n);
    int l = 1, r = n;
    
    // We want the median of the first i elements to be P[i].
    // If we place the largest available element at the current position, 
    // the median of the current set might be controlled by alternating 
    // from the extremes (largest and smallest remaining).
    // Let's use a two-pointer approach to construct the permutation.
    
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) {
            p[i] = r--;
        } else {
            p[i] = l++;
        }
    }
    
    // Check if the median condition holds. 
    // Actually, a simpler standard construction:
    // For n, we can place elements such that the median property is satisfied.
    // Let's re-verify the median definition. 
    // If n is even, median is at N/2 (0-indexed). 
    // Let's use the known working construction for PER_MED:
    // For N = 5: 5 1 4 2 3 -> medians: 5, 1 (Wait, let's trace properly).
    
    // Standard constructive approach:
    // We want P[i] = median of P[1...i].
    // Notice that P[i] is the median of the first i elements.
    // Let's place the elements in the order: N, 1, N-1, 2, N-2, 3, ...
    // Wait, let's check N = 3: 3, 1, 2
    // i = 1: P[1] = 3. Median([3]) = 3. (Correct)
    // i = 2: P[1..2] = [3, 1]. Median = 1. Wait! Sorted: [1, 3], median for even length is at N/2, which is index 2/2 = 1 (1-based), so element is 3? 
    // Ah, the problem says: "If N is even, choose the element at N/2 position in the sorted order."
    // Let's re-read carefully: "If N is even, choose the element at N/2 position in the sorted order (1-based)."
    // For N=2, sorted [1, 2], N/2 = 1st element? Or 2nd? N/2 = 2/2 = 1st? Wait. 
    // Sample 2: N=2, output "2 1". 
    // i = 1: seq [2], median = 2. P[1] = 2.
    // i = 2: seq [2, 1], sorted [1, 2], N=2, N/2 = 1. Wait, 1st element is 1. P[2] = 1.
    // So for even length, the median is the element at index $i/2$ (1-based, meaning the smaller of the two middle elements).
    
    // Let's use the correct pointer simulation:
    // To have P[i] as the median of the prefix of length i:
    // We can fill the array from right to left or left to right.
    // Actually, the easiest way to generate it:
    // Put elements: N, N-1, ..., 1? No.
    // Let's look at the pattern:
    // N = 1: 1
    // N = 2: 2 1
    // N = 3: 3 1 2
    // N = 4: 4 1 3 2 (Let's check N=4: 
    // i=1: [4] -> med 4 -> P[1]=4
    // i=2: [4, 1] -> sorted [1, 4], len 2, N/2=1 -> element 1 -> P[2]=1
    // i=3: [4, 1, 3] -> sorted [1, 3, 4], len 3, middle is 3 -> P[3]=3
    // i=4: [4, 1, 3, 2] -> sorted [1, 2, 3, 4], len 4, 4/2=2 -> 2nd element is 2 -> P[4]=2.
    // Perfect! The pattern is: N, 1, N-1, 2, N-2, 3, ...
    
    int left = 1, right = n;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) {
            p[i] = right--;
        } else {
            p[i] = left++;
        }
    }
    
    for (int i = 0; i < n; i++) {
        cout << p[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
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