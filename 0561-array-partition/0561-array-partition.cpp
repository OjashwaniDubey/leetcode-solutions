class Solution {
public:
    int arrayPairSum(vector<int>& nums) {
        int n = nums.size()/2;
        int score = 0;
        sort(nums.begin(), nums.end());
        for(int i = 0; i < 2*n; i=i+2){
            score += nums[i];
        }
        return score;
    }
};