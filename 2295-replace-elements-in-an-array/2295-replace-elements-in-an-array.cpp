class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        unordered_map<int, int> mp;
        for(int i = 0; i < n; i++){
            mp[nums[i]] = i;
        }
        for(const auto& op : operations){
            int x = op[0], y = op[1];
            int index = mp[x];
            nums[index] = y;
            mp.erase(x);
            mp[y] = index;
        }
        return nums;
    }
};