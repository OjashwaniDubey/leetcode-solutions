class Solution {
public:
    int maximumUniqueSubarray(vector<int>& nums) {
        int n = nums.size();
        int left = 0;
        int sum = 0;
        int maxScore = 0;

        unordered_set<int> st;

        for (int right = 0; right < n; right++) {

            while (st.count(nums[right])) {
                sum -= nums[left];
                st.erase(nums[left]);
                left++;
            }

            st.insert(nums[right]);
            sum += nums[right];

            maxScore = max(maxScore, sum);
        }

        return maxScore;
    }
};