#include <bits/stdc++.h>
using namespace std;

// Function to compute LCS length
int LCS(string &s1, string &s2) {
    int n = s1.size();
    int m = s2.size();
    
    // dp[i][j] = LCS length of s1[0..i-1] and s2[0..j-1]
    vector<vector<int>> dp(n+1, vector<int>(m+1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i-1] == s2[j-1])
                dp[i][j] = 1 + dp[i-1][j-1]; // match
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]); // skip one character
        }
    }

    return dp[n][m]; // LCS length
}

// Optional: Reconstruct the LCS string
string getLCS(string &s1, string &s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n+1, vector<int>(m+1, 0));

    // fill dp table
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i-1] == s2[j-1])
                dp[i][j] = 1 + dp[i-1][j-1];
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
        }
    }

    // reconstruct LCS string
    string lcs = "";
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (s1[i-1] == s2[j-1]) {
            lcs += s1[i-1];
            i--; j--;
        } else if (dp[i-1][j] > dp[i][j-1]) i--;
        else j--;
    }
    reverse(lcs.begin(), lcs.end());
    return lcs;
}

// ---------------- Main ----------------
int main() {
    string s1, s2;
    cin >> s1 >> s2;

    int length = LCS(s1, s2);
    string lcs_str = getLCS(s1, s2);

    cout << "LCS length: " << length << "\n";
    cout << "LCS string: " << lcs_str << "\n";

    return 0;
}
