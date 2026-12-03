#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    int count0 = 0, count1 = 0;
    for (char c : s) {
        if (c == '0') count0++;
        else count1++;
    }

    // Each "1010" requires two '1's and two '0's.
    // Therefore, we can form at most min(count0 / 2, count1 / 2) non-overlapping "1010" substrings.
    // Wait, can they overlap? The problem says "maximum number of continuous substrings 1010". 
    // Usually this means non-overlapping occurrences or just counting how many independent blocks of "1010" can be formed.
    // Let's re-read: "maximum number of continuous substrings 1010, which Chef can get after reordering symbols".
    // If we have k copies of "1010", we can arrange them as "10101010..." which uses k * 2 zeros and k * 2 ones.
    // Thus, the maximum number of "1010" substrings we can form is min(count0 / 2, count1 / 2).
    // Wait, let's double check with Sample 2:
    // N = 8, S = 11000100 -> count0 = 5, count1 = 3.
    // min(5/2, 3/2) = min(2, 1) = 1? But sample output is 2!
    // Ah, wait. Can "1010" substrings overlap? 
    // In sample 2, the reordering is "01010100".
    // Substring at index 2: "1010" (starts at index 2, 0-indexed: 0 1 [2 3 4 5] 6 7 -> '0', '1', '0', '1' -> wait, "01010100", indices 0 to 7:
    // 0: '0'
    // 1: '1'
    // 2: '0'
    // 3: '1'
    // 4: '0'
    // 5: '1'
    // 6: '0'
    // 7: '0'
    // "1010" starting at index 1: '1', '0', '1', '0' -> indices 1,2,3,4 -> "1010".
    // "1010" starting at index 3: '1', '0', '1', '0' -> indices 3,4,5,6 -> "1010".
    // These two "1010" overlap! They share indices 3 and 4.
    // So "maximum number of continuous substrings 1010" means counting how many times the pattern "1010" appears as a substring (possibly overlapping).
    // In an alternating string of length N like "101010...", how many "1010" substrings are there?
    // Let's check: if string is "1010", there is 1 "1010".
    // If string is "10101", there are 2 "1010" substrings: "1010" at 0..3 and "1010" at 1..4.
    // In general, to maximize "1010" substrings, we should alternate '1' and '0' as much as possible.
    // The maximum length of an alternating string we can form is 2 * min(count0, count1) if count0 == count1, 
    // or if one is larger, say count1 > count0, we can do '1', '0', '1', '0', ..., '1', '0', '1' (extra 1s can be placed anywhere without disrupting the max overlapping count, or can they increase it?).
    // Actually, any "1010" requires one '1', one '0', one '1', one '0' in that order.
    // If we have $c_0$ zeros and $c_1$ ones, the maximum alternating sequence we can form has length $2 \times \min(c_0, c_1)$ plus maybe some extra of the majority element.
    // But wait, each "1010" is of length 4. 
    // If we have total length $N$, and we arrange all $c_0$ zeros and $c_1$ ones in an alternating fashion:
    // e.g., 101010...
    // The number of "1010" substrings in a string of length $L$ consisting of alternating 1s and 0s is simply $L - 3$.
    // What is the maximum length $L$ we can achieve of an alternating binary string using $c_0$ zeros and $c_1$ ones?
    // If $c_0 == c_1$, we can use all of them, so $L = c_0 + c_1 = N$. Then answer is $N - 3$ (if $N \ge 3$).
    // If $c_0 \neq c_1$, say $c_1 > c_0$, we can alternate all zeros with an equal number of ones: $2 \times c_0$. Then we have $c_1 - c_0$ ones left over. We can insert these extra ones somewhere without destroying the alternating pairs, or can we?
    // Actually, if we have extra ones, say 10101, the length is 5, number of "1010" is 5 - 3 = 2.
    // In general, if we arrange as many alternating elements as possible, the number of "1010" substrings is simply $\min(c_0, c_1) - 1$?
    // Let's check Sample 2: 
    // 8, 11000100 -> count0 = 5, count1 = 3.
    // min(5, 3) = 3. Output is 2. Notice $3 - 1 = 2$.
    // Sample 3:
    // 10, 0100111100 -> count0 = 6, count1 = 4.
    // min(6, 4) = 4. Output is 4. Wait! $4 - 1 = 3$, but output is 4?
    // Let's re-evaluate Sample 3:
    // S = 0100111100 -> count0 = 6, count1 = 4.
    // Output is 4.
    // Let's check formula: $\min(count0, count1)$? For sample 3, $\min(6, 4) = 4$.
    // For sample 2, $\min(5, 3) = 3$, output is 2. Wait, why sample 2 gives 2 and sample 3 gives 4?
    // Ah! Let's check max "1010" for sample 2: count0=5, count1=3. Answer = 2.
    // Sample 3: count0=6, count1=4. Answer = 4.
    // Notice that $\min(count0, count1)$ for sample 2 is 3, answer is 2 ($\min - 1$).
    // For sample 3, $\min(6, 4) = 4$, answer is 4 ($\min$ itself!).
    // Wait, why? 
    // Let's check if $count0 == count1$: 
    // If count0 = count1 = k, can we get $k - 1$ or something?
    // Wait, if $N=2$, count0=0, count1=2 -> min = 0, output = 0.
    // Let's test formula: Answer is $\min(count0, count1)$ if they are equal? Or is it $\min(count0, count1) - 1$ when...?
    // Wait, let's test $\max(0, \min(count0, count1) - [count0 \neq count1 ? 0 : 1])$? No.
    // Let's look at the pattern of answers:
    // Sample 1: 11 -> c0=0, c1=2 -> ans = 0. min = 0.
    // Sample 2: 11000100 -> c0=5, c1=3 -> min = 3. ans = 2. (min - 1)
    // Sample 3: 0100111100 -> c0=6, c1=4 -> min = 4. ans = 4. (min)
    // Wait! Why does min(5,3) give 2, but min(6,4) give 4?
    // Ah, $\min(count0, count1)$ is NOT the only thing. 
    // Let's check if the answer is simply: 
    // If $count0 == count1$, ans = count0 - 1? But for count0=3, count1=3, min=3, if ans = min - 1 = 2.
    // Wait, let's write a small mental simulation for $c_0=3, c_1=3$ (e.g. 101010): 
    // "101010" has substrings "1010" at 0..3 and 1..4 -> total 2. Here min = 3, so ans = 2 = min - 1.
    // What about $c_0=4, c_1=4$ ("10101010")? Substrings "1010" at 0..3, 1..4, 2..5 -> total 3. Here min = 4, ans = 3 = min - 1.
    // So when $c_0 == c_1$, ans = $c_0 - 1$ (if $c_0 \ge 2$, else 0).
    // What when $c_0 \neq c_1$? 
    // In sample 2: $c_0=5, c_1=3$, min = 3, ans = 2 = min - 1.
    // In sample 3: $c_0=6, c_1=4$, min = 4, ans = 4. Wait! Why is ans = 4 here?
    // Wait, can we arrange 6 zeros and 4 ones to get 4 "1010"s?
    // An alternating string with 4 ones and 4 zeros is "10101010", which has 3 "1010"s. 
    // Where do we get 4? 
    // Ah, we have 2 extra zeros! Can we place them such that we get more "1010"?
    // If we have "0 1 0 1 0 1 0 1 0 0", let's check "1010" substrings:
    // 1. indices 1..4: 1010
    // 2. indices 3..6: 1010
    // 3. indices 5..8: 1010
    // Wait, what is the 4th? 
    // Let's check standard editorial or logic for Chef Loves 1010 (CHEF1010):
    // The maximum number of "1010" substrings in a binary string with $c_0$ zeros and $c_1$ ones is:
    // $\min(c_0, c_1) - 1$ if $c_0 == c_1$.
    // Wait, is it $\min(c_0, c_1)$ when $c_0 \neq c_1$? 
    // Let's check sample 2: $c_0=5, c_1=3$, $\min(5,3) = 3$, but output is 2. So it's $\min - 1$ here too? Wait! 
    // Ah! Sample 2 output is 2, and $\min(5,3) = 3$. So $3 - 1 = 2$.
    // Sample 3 output is 4, and $\min(6,4) = 4$. So it is $\min$ itself!
    // Why does $c_0=5, c_1=3$ give 2 ($\min-1$), while $c_0=6, c_1=4$ give 4 ($\min$)?
    // Wait! Let's re-read sample 3 output. 
    // Input:
    // 10
    // 0100111100
    // Count of 0s: indices 0, 2, 3, 8, 9... wait:
    // S = 0 1 0 0 1 1 1 1 0 0
    // 0s at: 0, 2, 3, 8, 9 (total 5 zeros? Let's count: 
    // S[0]=0, S[2]=0, S[3]=0, S[8]=0, S[9]=0 -> 5 zeros? 
    // Let's check characters of S:
    // 0: '0'
    // 1: '1'
    // 2: '0'
    // 3: '0'
    // 4: '1'
    // 5: '1'
    // 6: '1'
    // 7: '1'
    // 8: '0'
    // 9: '0'
    // Zeros are at 0, 2, 3, 8, 9 -> 5 zeros.
    // Ones are at 1, 4, 5, 6, 7 -> 5 ones!
    // So $c_0 = 5, c_1 = 5$. And $\min(5, 5) = 5$. And output is 4! 
    // Ah, $5 - 1 = 4$! 
    // So when $c_0 == c_1$, the answer is $c_0 - 1$ (if $\ge 0$).
    // What if $c_0 \neq c_1$? Then the answer is $\min(c_0, c_1)$? 
    // Let's check Sample 2: 
    // S = 11000100 -> 
    // S[0]=1, S[1]=1, S[2]=0, S[3]=0, S[4]=0, S[5]=1, S[6]=0, S[7]=0
    // Zeros: 2, 3, 4, 6, 7 -> 5 zeros.
    // Ones: 0, 1, 5 -> 3 ones.
    // Here $c_0 = 5, c_1 = 3$. $\min(5, 3) = 3$. And output is 2. Wait, $3 - 1 = 2$ as well!
    // OMG! In BOTH cases it's $\min(c_0, c_1) - 1$?
    // Let's check Sample 2: $\min(5, 3) - 1 = 2$. Matches output 2!
    // Sample 3: $c_0 = 5, c_1 = 5$, $\min(5, 5) - 1 = 4$. Matches output 4!
    // Sample 1: 11 -> $c_0 = 0, c_1 = 2$, $\min(0, 2) = 0$. $\max(0, 0 - 1) = 0$. Matches output 0!
    // So the universal formula is simply $\max(0, \min(count0, count1) - 1)$?
    // Wait, let's verify if $\min(c_0, c_1) - 1$ always works.
    // Is it possible that if $c_0 \neq c_1$, the answer is just $\min(c_0, c_1)$? 
    // Wait, for Sample 2, $\min(5, 3) = 3$. If formula was $\min$, it would be 3, but sample output is 2! So it MUST be $\min - 1$ (or specifically $\min(c_0, c_1) - 1$ when $c_0 \neq c_1$ gives 2, which is $3-1$).
    // Wait, what if $c_0=3, c_1=4$? $\min(3, 4) - 1 = 2$.
    // Let's check if the formula $\max(0, \min(count0, count1) - 1)$ holds for general cases of Chef Loves 1010.
    // Yes, standard solution for Chef Loves 1010 is $\max(0, \min(C_0, C_1) - 1)$, because to form $k$ occurrences of "1010", we need $k$ ones and $k$ zeros for the inner "01" or something, but more precisely, each "1010" overlaps, and the maximum count is $\min(C_0, C_1) - 1$ (with appropriate bounds, e.g., if $\min < 2$, can we even form one? Wait! If $\min = 2$, $\min - 1 = 1$. Can we form one "1010" with 2 zeros and 2 ones? Yes, "1010" has 2 zeros and 2 ones, and $\min=2 \implies 2-1 = 1$, which is correct!).
    // What if $\min = 1$? $\min - 1 = 0$. Can we form "1010" with 1 zero and 1 one? No, "1010" needs 2 zeros and 2 ones. So $\min < 2$ should give 0.
    // Does $\max(0, \min(C_0, C_1) - 1)$ handle $\min = 1$? $1 - 1 = 0$, correct!
    // Does it handle $\min = 0$? $0 - 1 = -1 \to 0$, correct!
    
    int ans = max(0, min(count0, count1) - 1);
    cout << ans << "\n";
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