
class Solution {
public:
    long long minimumCost(vector<int>& nums,
                          vector<int>& cost, int k) {

        int n = nums.size();

        vector<long long> prefN(n + 1, 0);
        vector<long long> prefC(n + 1, 0);
        vector<long long> suffixC(n + 1, 0);

        // Prefix sum of nums and cost
        for (int i = 0; i < n; i++) {
            prefN[i + 1] = prefN[i] + nums[i];
            prefC[i + 1] = prefC[i] + cost[i];
        }

        // Suffix sum of cost
        for (int i = n - 1; i >= 0; i--) {
            suffixC[i] = suffixC[i + 1] + cost[i];
        }

        // dp[i] = minimum cost to divide nums[i...n-1]
        vector<long long> dp(n + 1, LLONG_MAX);

        dp[n] = 0;

        for (int i = n - 1; i >= 0; i--) {

            for (int j = i; j < n; j++) {

                // Sum of cost[i...j]
                long long segmentCost =
                    prefC[j + 1] - prefC[i];

                // Sum of nums[0...j]
                long long numsSum = prefN[j + 1];

                long long current =
                    numsSum * segmentCost + dp[j + 1];

                // Penalty for starting another subarray
                if (j + 1 < n) {
                    current += 1LL * k * suffixC[j + 1];
                }

                dp[i] = min(dp[i], current);
            }
        }

        return dp[0] + 1LL * k * prefC[n];
    }
};
