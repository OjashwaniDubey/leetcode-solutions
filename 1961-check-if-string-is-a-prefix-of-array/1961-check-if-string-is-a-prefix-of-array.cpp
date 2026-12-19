class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int n = s.size();
        int idx = 0;
        for(const string& word : words){
            for(char ch : word){
                if(idx < n && ch == s[idx]){
                    ++idx;
                }
                else return false;
            }
            if(idx == n) return true;
        }
        return false;
    }
}; 