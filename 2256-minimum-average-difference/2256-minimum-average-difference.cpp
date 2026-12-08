class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n=nums.size();
        int mini=INT_MAX, miniInd=0;
        long long preSum=0;
        long long postSum = accumulate(nums.begin(), nums.end(), 0LL);   
        for(int i=0; i<n; i++){
            preSum += nums[i];
            postSum -= nums[i];
            long long rightAvg = (i==n-1)? 0:postSum/(n-1-i);   
            long long avgDiff = abs(preSum/(i+1) - rightAvg);
            if(avgDiff < mini){
                mini = avgDiff;
                miniInd = i;
            }
        }
        return miniInd;
    }
};