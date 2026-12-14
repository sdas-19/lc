class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int ans = 0;

        vector<vector<int>> dp = grid;
        for (int r = m - 2; r >= 0; --r) {
            for (int c = 1; c < n - 1; ++c) {
                if (dp[r][c] == 1) {
                    dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                    ans += dp[r][c] - 1;
                }
            }
        }
        for (int r = 1; r < m; ++r) {
            for (int c = 1; c < n - 1; ++c) {
                if (grid[r][c] == 1) {
                    grid[r][c] = 1 + min({grid[r - 1][c - 1], grid[r - 1][c], grid[r - 1][c + 1]});
                    ans += grid[r][c] - 1;
                }
            }
        }

        return ans;
        
    }
};