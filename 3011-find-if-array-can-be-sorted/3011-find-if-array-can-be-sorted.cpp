class Solution {
public:
    bool canSortArray(vector<int>& nums) {
        int n = nums.size();
        int prevMax = INT_MIN;
        int i = 0;

        while (i < n) {
            int bits = __builtin_popcount(nums[i]);

            int currMin = nums[i];
            int currMax = nums[i];

            // Process the current group
            while (i < n &&
                   __builtin_popcount(nums[i]) == bits) {
                currMin = min(currMin, nums[i]);
                currMax = max(currMax, nums[i]);
                i++;
            }

            // Check the boundary between groups
            if (prevMax > currMin) {
                return false;
            }

            prevMax = currMax;
        }

        return true;
    }
};