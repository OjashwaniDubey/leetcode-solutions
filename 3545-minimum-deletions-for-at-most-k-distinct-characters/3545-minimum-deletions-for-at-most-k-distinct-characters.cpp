class Solution {
public:
    int minDeletion(string s, int k) {
        int n = s.size();
        int count = 0;

        unordered_map<char, int> mp;

        for(int i = 0; i < n; i++){
            mp[s[i]]++;
        }

        vector<int> freq;

        for(auto it : mp){
            freq.push_back(it.second);
        }

        sort(freq.begin(), freq.end());

        int distinct = freq.size();

        while(distinct > k){
            count += freq[0];
            freq.erase(freq.begin());
            distinct--;
        }

        return count;
    }
};