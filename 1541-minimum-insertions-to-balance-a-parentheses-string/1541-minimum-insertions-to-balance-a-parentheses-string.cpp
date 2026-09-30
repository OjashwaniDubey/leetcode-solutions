class Solution {
public:
    int minInsertions(string s) {
        int ans = 0;
        int balance = 0;

        for (int i = 0; i < s.size(); i++) {

            if (s[i] == '(') {
                balance += 2;
            }
            else {
                if (balance == 0) {
                    ans++;
                    balance += 2;
                }

                balance--;

                if (i + 1 < s.size() && s[i + 1] == ')') {
                    balance--;
                    i++;
                }
                else {
                    ans++;
                    balance--;
                }
            }
        }

        ans += balance;
        return ans;
    }
};