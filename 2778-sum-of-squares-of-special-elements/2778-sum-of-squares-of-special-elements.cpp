class Solution {
public:
    int sumOfSquares(vector<int>& nums) {
        int n = nums.size();
        int squareSum = 0;
        for(int i = 1; i <= n; i++){
            if(n % i == 0){
                squareSum += nums[i-1]*nums[i-1];
            }
        }
        return squareSum;
    }
};