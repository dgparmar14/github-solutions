class Solution {
public:
    int solve(int amount, vector<int>& coins, int i, vector<vector<int>>& dp) {
        if (amount == 0)
            return 1;
        if (i == 0) {
            return amount % coins[0] == 0;
        }
        if (dp[i][amount] != -1)
            return dp[i][amount];
        // include
        int include = 0;
        if (amount >= coins[i]) {
            include = solve(amount - coins[i], coins, i, dp);
        }

        int exclude = solve(amount, coins, i - 1, dp);

        return dp[i][amount] = include + exclude;
    }
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        // vector<vector<int>> dp(n, vector<int>(amount + 1, -1));
        // return solve(amount, coins, n - 1, dp);
        vector<vector<unsigned long long>> dp(n, vector<unsigned long long>(amount + 1, 0));
        // tabulation
        // base case

        dp[0][0] = 1;
        for (int i = 0; i < n; i++)
            dp[i][0] = 1;

        for (int amv = 1; amv <= amount; amv++) {
            dp[0][amv] = amv % coins[0] == 0;
        }

        for (int i = 1; i < n; i++) {
            for (int amv = 1; amv <= amount; amv++) {
                int exclude = dp[i - 1][amv];
                int include = 0;
                if (amv >= coins[i]) {
                    include = dp[i][amv - coins[i]];
                }
                dp[i][amv] = include + exclude;
            }
        }

        return dp[n - 1][amount];
    }
};