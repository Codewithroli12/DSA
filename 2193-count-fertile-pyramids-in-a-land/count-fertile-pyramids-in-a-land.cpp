class Solution {
public:
    int count(vector<vector<int>> grid) {
        int m = grid.size(), n = grid[0].size();
        int total = 0;

        // Traverse bottom-up to find regular pyramids
        for (int i = m - 2; i >= 0; --i) {
            for (int j = 1; j < n - 1; ++j) {
                if (grid[i][j] == 1 && grid[i + 1][j] > 0) {
                    grid[i][j] = 1 + min(grid[i + 1][j - 1], grid[i + 1][j + 1]);
                    total += grid[i][j] - 1; // Subtract 1 because height must be >= 2
                }
            }
        }
        return total;
    }

    int countPyramids(vector<vector<int>>& grid) {
        int ans = count(grid);               // Count normal pyramids
        reverse(grid.begin(), grid.end());   // Flip grid upside down
        ans += count(grid);                  // Count inverse pyramids
        return ans;
    }
};