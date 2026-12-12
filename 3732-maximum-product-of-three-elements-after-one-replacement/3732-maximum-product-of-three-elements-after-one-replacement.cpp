class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long maxx1 = 0;
        long long maxx2 = 0;
        for(int x : nums){
            long long v = abs(x);
            if(v > maxx1){
                maxx2 = maxx1;
                maxx1 = v;
            }
            else if(v > maxx2) maxx2 = v;
        }
        return maxx1 * maxx2 * 100000LL;
    }
};