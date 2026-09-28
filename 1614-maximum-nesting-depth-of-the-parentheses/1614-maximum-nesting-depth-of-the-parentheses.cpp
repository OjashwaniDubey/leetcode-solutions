class Solution {
public:
    int maxDepth(string s) {
        int n = s.size();
        stack<char> st;
        int ans = 0;
        for(char ch : s){
            if(ch == '('){
                st.push(ch);
                ans = max(ans, (int)st.size());
            }
            else if(ch == ')') st.pop();
        }
        return ans;
    }
};