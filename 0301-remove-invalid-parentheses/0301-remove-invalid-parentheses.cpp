class Solution {
public:

    unordered_set<string> st;

    void solve(string &s, int index, int leftRemove, int rightRemove,
               int balance, string current) {

        // We have processed the whole string
        if (index == s.size()) {

            // All required removals must be used
            if (leftRemove == 0 && rightRemove == 0 && balance == 0) {
                st.insert(current);
            }

            return;
        }

        char ch = s[index];

        // --------------------------------
        // CASE 1: Current character is '('
        // --------------------------------
        if (ch == '(') {

            // Option 1: Remove it
            if (leftRemove > 0) {
                solve(s, index + 1, leftRemove - 1,
                      rightRemove, balance, current);
            }

            // Option 2: Keep it
            solve(s, index + 1, leftRemove,
                  rightRemove, balance + 1,
                  current + ch);
        }

        // --------------------------------
        // CASE 2: Current character is ')'
        // --------------------------------
        else if (ch == ')') {

            // Option 1: Remove it
            if (rightRemove > 0) {
                solve(s, index + 1, leftRemove,
                      rightRemove - 1, balance, current);
            }

            // Option 2: Keep it
            // We can only keep ')' if there is
            // an unmatched '(' before it.
            if (balance > 0) {
                solve(s, index + 1, leftRemove,
                      rightRemove, balance - 1,
                      current + ch);
            }
        }

        // --------------------------------
        // CASE 3: Letter
        // --------------------------------
        else {
            solve(s, index + 1, leftRemove,
                  rightRemove, balance,
                  current + ch);
        }
    }


    vector<string> removeInvalidParentheses(string s) {

        int leftRemove = 0;
        int rightRemove = 0;

        // Find the minimum number of '(' and ')' to remove
        for (char ch : s) {

            if (ch == '(') {
                leftRemove++;
            }

            else if (ch == ')') {

                if (leftRemove > 0) {
                    // Match this ')' with a previous '('
                    leftRemove--;
                }
                else {
                    // Extra ')'
                    rightRemove++;
                }
            }
        }

        solve(s, 0, leftRemove, rightRemove, 0, "");

        return vector<string>(st.begin(), st.end());
    }
};