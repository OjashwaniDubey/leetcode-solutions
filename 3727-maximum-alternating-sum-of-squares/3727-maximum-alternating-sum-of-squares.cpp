class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        int n = nums.size();
        long long score = 0;
        vector<long long> squares;
        for(int i = 0; i < n; i++){
            squares.push_back(1LL*nums[i]*nums[i]);
        }
        sort(squares.begin(), squares.end());
        for(int i = n-1; i >= n/2; i--){
            score += squares[i];
        }
        for(int i = 0; i < n/2; i++){
            score -= squares[i];
        }
        return score;
    }
};