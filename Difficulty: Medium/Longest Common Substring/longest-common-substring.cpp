class Solution {
  public:
    int longCommSubstr(const string& s1, const string& s2) {
        if (s1.empty() || s2.empty()) return 0;

        const string& a = (s1.size() >= s2.size()) ? s1 : s2;
        const string& b = (s1.size() >= s2.size()) ? s2 : s1;

        int n = a.size();
        int m = b.size();
        vector<int> dp(m + 1, 0);
        int maxLen = 0;

        for (int i = 1; i <= n; ++i) {
            for (int j = m; j >= 1; --j) {
                if (a[i - 1] == b[j - 1]) {
                    dp[j] = dp[j - 1] + 1;
                    maxLen = max(maxLen, dp[j]);
                } else {
                    dp[j] = 0;
                }
            }
        }

        return maxLen;
    }
};