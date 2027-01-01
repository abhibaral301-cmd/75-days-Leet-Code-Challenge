class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        long long left = *max_element(nums.begin(), nums.end());
        long long right = accumulate(nums.begin(), nums.end(), 0LL);

        auto canSplit = [&](long long limit) {
            int count = 1;
            long long sum = 0;

            for (int num : nums) {
                if (sum + num > limit) {
                    ++count;
                    sum = num;
                } else {
                    sum += num;
                }
            }
            return count <= k;
        };

        while (left < right) {
            long long mid = left + (right - left) / 2;
            if (canSplit(mid)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }

        return static_cast<int>(left);
    }
};