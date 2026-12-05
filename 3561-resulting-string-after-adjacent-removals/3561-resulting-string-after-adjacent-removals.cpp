class Solution {
public:
    string resultingString(string s) {
        int i = 0;

        while (i < (int)s.size() - 1) {

            if (abs(s[i] - s[i+1]) == 1 ||
                abs(s[i] - s[i+1]) == 25) {

                s.erase(i, 2);

                if (i > 0) {
                    i--;
                }
            }
            else {
                i++;
            }
        }

        return s;
    }
};