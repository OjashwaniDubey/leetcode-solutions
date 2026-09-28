class Solution {
public:
    int minAddToMakeValid(string s) {
        stack<char> st;
        int ans = 0;
        int open = 0;
        for(char ch : s){
            if(ch == '('){
                open++;
            }
            else{
                if(open > 0) open--;
                else{
                    ans++;
                }
            }
        }
        return ans + open;
    }
};