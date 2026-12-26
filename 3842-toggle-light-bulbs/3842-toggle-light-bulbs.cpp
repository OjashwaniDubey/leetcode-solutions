class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        //int n = bulbs.size();
        //vector<int> ans;
        //unordered_map<int, int> mp; 
        //for(int i = 0; i < n; i++){
        //    mp[bulbs[i]]++;
        //}
        //for(auto it : mp){
        //    if(it.second % 2 != 0) ans.push_back(it.first);
        //}
        //sort(ans.begin(), ans.end());
        //return ans;
        vector<bool> on(101, false);
        vector<int> ans;
        for(const int& bulb : bulbs){
            on[bulb] = !on[bulb];
        }
        for(int i = 1; i <= 100; i++){
            if(on[i]) ans.push_back(i);
        }
        return ans;
    }
};