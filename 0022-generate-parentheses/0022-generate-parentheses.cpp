class Solution {
public:

    void solve(string current, int open, int close, int n,
               vector<string>& ans) {

        // Base case:
        // We have used all n opening and n closing brackets
        if (open == n && close == n) {
            ans.push_back(current);
            return;
        }

        // Choice 1: Add '('
        // We can use '(' as long as we haven't used n of them
        if (open < n) {
            solve(current + '(', open + 1, close, n, ans);
        }

        // Choice 2: Add ')'
        // We can only close if there is an unmatched '('
        if (close < open) {
            solve(current + ')', open, close + 1, n, ans);
        }
    }

    vector<string> generateParenthesis(int n) {

        vector<string> ans;

        solve("", 0, 0, n, ans);

        return ans;
    }
};