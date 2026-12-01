class Solution {
public:
    int solve(vector<int>& nums, int target, int i, vector<vector<int>>& dp,
              int s) {
        if (i == 0) {
            int ways = 0;
            if (nums[0] - target == 0) {
                ways++;
            }
            if (nums[0] + target == 0) {
                ways++;
            }
            return ways;
        }
        if (target < -s || target > s)
            return 0;
        if (dp[i][target + s] != -1)
            return dp[i][target + s];

        int plus = solve(nums, target + nums[i], i - 1, dp, s);
        int minus = solve(nums, target - nums[i], i - 1, dp, s);

        return dp[i][target + s] = plus + minus;
    }

    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int s = 0;
        for (auto i : nums) {
            s += i;
        }
        if (abs(target) > s)
            return 0;

        // vector<vector<int>> dp(n, vector<int>(2 * s + 1, -1));
        // return solve(nums, target, n - 1, dp, s);

        // let's solve it using tabluation
        // same dp
        vector<vector<int>> dp(n, vector<int>(2 * s + 1, 0));

        // base case
        for (int i = -s; i <= s; i++) {
            int ways = 0;
            if (nums[0] - i == 0) {
                ways++;
            }
            if (nums[0] + i == 0) {
                ways++;
            }
            dp[0][i + s] = ways;
        }

        for (int i = 1; i < n; i++) {
            for (int j = -s; j <= s; j++) {
                int plus = 0;
                int minus = 0;

                int prev1 = j + nums[i];
                int prev2 = j - nums[i];

                if (prev1 >= -s && prev1 <= s)
                    plus = dp[i - 1][prev1 + s];

                if (prev2 >= -s && prev2 <= s)
                    minus = dp[i - 1][prev2 + s];

                dp[i][j + s] = plus + minus;
            }
        }

        return dp[n - 1][target + s];
    }
};