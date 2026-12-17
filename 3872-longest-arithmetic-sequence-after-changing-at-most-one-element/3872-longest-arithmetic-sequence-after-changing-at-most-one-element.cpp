class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        int m = n - 1;

        vector<long long> d(m);

        for (int i = 0; i < m; i++) {
            d[i] = (long long)nums[i + 1] - nums[i];
        }

        vector<int> L(m), R(m);

        for (int i = 0; i < m; i++) {
            L[i] = i;

            if (i > 0 && d[i] == d[i - 1])
                L[i] = L[i - 1];
        }
        for (int i = m - 1; i >= 0; i--) {
            R[i] = i;

            if (i + 1 < m && d[i] == d[i + 1])
                R[i] = R[i + 1];
        }

        int ans = 2;
        for (int i = 0; i < m; i++) {
            ans = max(ans, R[i] - L[i] + 2);
        }
        for (int i = 0; i < m; i++) {
            int len = R[i] - L[i] + 2;

            if (L[i] > 0 || R[i] < m - 1)
                ans = max(ans, len + 1);
        }

        for (int k = 1; k < n - 1; k++) {

            long long sum = (long long)nums[k - 1] + nums[k + 1];

            if (sum % 2 != 0)
                continue;

            long long diff = sum / 2 - nums[k - 1];

            int left = k - 1;
            int right = k + 1;
            if (k - 2 >= 0 && d[k - 2] == diff)
                left = L[k - 2];
            if (k + 1 < m && d[k + 1] == diff)
                right = R[k + 1] + 1;

            ans = max(ans, right - left + 1);
        }

        return min(ans, n);
    }
};