class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        if (n > m) return false;

        vector<int> pre(n + 1, -1);
        vector<int> suf(n + 1, m);

        // Prefix: earliest matching positions
        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j == m) break;

            pre[i + 1] = j;
            j++;
        }

        // Already a subsequence
        if (pre[n] != -1) return true;

        // Suffix: latest matching positions
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) break;

            suf[i] = j;
            j--;
        }

        // Try replacing each character
        for (int i = 0; i < n; i++) {
            if (pre[i] == -1 && i > 0) continue;

            if (suf[i + 1] == m && i < n - 1) continue;

            int left = (i == 0 ? -1 : pre[i]);
            int right = (i == n - 1 ? m : suf[i + 1]);

            if (left + 1 < right) {
                return true;
            }
        }

        return false;
    }
};