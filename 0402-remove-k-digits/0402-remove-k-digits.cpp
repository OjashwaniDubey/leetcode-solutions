class Solution {
public:
    string removeKdigits(string num, int k) {
        string ans = "";

        for (char c : num) {
            while (!ans.empty() && k > 0 && ans.back() > c) {
                ans.pop_back();
                k--;
            }

            ans.push_back(c);
        }

        // If removals are still remaining, remove from the end
        while (k > 0) {
            ans.pop_back();
            k--;
        }

        // Remove leading zeroes
        int i = 0;
        while (i < ans.size() && ans[i] == '0') {
            i++;
        }

        ans = ans.substr(i);

        // If nothing remains, return zero
        return ans.empty() ? "0" : ans;
    }
};