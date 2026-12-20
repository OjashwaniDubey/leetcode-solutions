class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long sum = 0;

        for(int j = 0; j < n; j++) {
            int mini = nums[j];
            int maxi = nums[j];

            for(int i = j; i < n; i++) {
                mini = min(mini, nums[i]);
                maxi = max(maxi, nums[i]);

                sum += (long long)maxi - mini;
            }
        }

        return sum;
    }
};