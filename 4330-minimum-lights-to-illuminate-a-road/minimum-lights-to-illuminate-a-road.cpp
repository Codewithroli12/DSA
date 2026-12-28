class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        auto ravelunico = lights;

        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int coverage = 0, ans = 0;
        int lastCovered = -1;

        for (int i = 0; i < n; i++) {
            coverage += diff[i];

            if (coverage == 0 && i > lastCovered) {
                ans++;
                lastCovered = i + 2;
            }
        }

        return ans;
    }
};