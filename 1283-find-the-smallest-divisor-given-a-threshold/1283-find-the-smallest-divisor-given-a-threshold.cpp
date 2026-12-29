class Solution {
public:
    long long sumByD(vector<int>& nums, int div) {
        long long sum = 0;
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            sum += ceil((double)nums[i] / (double)div);
        }

        return sum;
    }

    int smallestDivisor(vector<int>& nums, int limit) {
        int n = nums.size();

        if (n > limit)
            return -1;

        int low = 1;
        int high = *max_element(nums.begin(), nums.end());

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (sumByD(nums, mid) <= limit) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
};