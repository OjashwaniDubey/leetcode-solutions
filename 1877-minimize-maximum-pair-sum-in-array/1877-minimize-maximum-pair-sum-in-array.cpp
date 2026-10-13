class Solution {
public:
    int minPairSum(vector<int>& nums) {
        int n = nums.size();
        int maxi = -1e9;
        sort(nums.begin(), nums.end());
        int i = 0;
        int j = n-1;
        while(j > i){
            maxi = max(maxi, nums[i]+nums[j]);
            i++;
            j--;
        }
        return maxi;
    }
};