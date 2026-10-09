class Solution {
public:
    int longestBalanced(string s) {
        int n = s.size();
        int ans = 0;
        for(int left = 0; left < n; left++){
            unordered_map<char, int> freq;
            for(int right = left; right < n; right++){
                freq[s[right]]++;
                bool balanced = true;
                int expected = freq.begin()->second;
                for(auto &it : freq){
                    if(expected != it.second){
                        balanced = false;
                        break;
                    }
                }
                if(balanced) ans = max(ans, right-left+1);
            }
        }
        return ans;
    }
};