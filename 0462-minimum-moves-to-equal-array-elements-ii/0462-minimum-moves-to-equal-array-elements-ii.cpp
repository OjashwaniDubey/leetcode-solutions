class Solution {
public:
    int minMoves2(vector<int>& nums) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        int idx = 0;
        int ans = 0;
        if(n % 2 == 0) idx = n/2 - 1;
        else if(n % 2 != 0) idx = n/2;
        for(int i = 0; i < idx; i++){
            ans += nums[idx] - nums[i];
        }
        for(int i = idx+1; i < n; i++){
            ans += nums[i] - nums[idx];
        }
        return ans;
    }
};