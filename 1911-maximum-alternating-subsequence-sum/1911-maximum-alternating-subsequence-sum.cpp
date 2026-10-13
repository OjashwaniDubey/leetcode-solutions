class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        int n = nums.size();
        long long even = 0;
        long long odd = 0;
        for(int x : nums){
            long long newEven = max(even, odd-x);
            long long newOdd = max(odd, even+x);
            even = newEven;
            odd = newOdd;
        }
        return odd;
    }
};