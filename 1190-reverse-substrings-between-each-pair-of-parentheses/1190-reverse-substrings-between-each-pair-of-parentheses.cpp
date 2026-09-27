class Solution {
public:
    string reverseParentheses(string s) {
        int n = s.size();
        string result = "";
        vector<char> temp;
        for(int i = 0; i < n; i++){
            temp.push_back(s[i]);
        }
        while(true){
        int m = temp.size();
        int open = -1;
        int close = -1;
        for(int i = 0; i < m; i++){
            if(temp[i] == '(') open = i;
            else if(temp[i] == ')'){
                close = i;
                break;
            }
        }
        if(close == -1) break;
        int l = open + 1;
        int r = close - 1;
        while(l < r){
            swap(temp[l], temp[r]);
            l++;
            r--;
        }
        temp.erase(temp.begin() + close);
        temp.erase(temp.begin() + open);
        }
        for(char ch : temp){
            result += ch;
        }
        return result;
    }
};