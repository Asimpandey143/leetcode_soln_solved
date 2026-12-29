class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);
        for (auto& e : edges) {
            pre[e[1]] |= 1 << e[0];
        }
        int tot = 1 << n;
        vector<int> dp(tot, -1);
        dp[0] = 0;
        for (int m = 0; m < tot; m++) {
            if (dp[m] == -1) continue;
            int p = __builtin_popcount(m) + 1;
            for (int i = 0; i < n; i++) {
                if (!(m & (1 << i)) && (m & pre[i]) == pre[i]) {
                    int nm = m | (1 << i);
                    dp[nm] = max(dp[nm], dp[m] + score[i] * p);
                }
            }
        }
        return dp[tot - 1];
    }
};