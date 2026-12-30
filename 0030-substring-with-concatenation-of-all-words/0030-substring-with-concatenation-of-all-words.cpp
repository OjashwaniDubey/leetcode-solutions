class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        int n = s.size();
        int m = words.size();
        vector<int> ans;
        if (n == 0 || m == 0) return ans;

        int w = words[0].size(); // length of each word
        int totalLen = m * w;
        if (n < totalLen) return ans;

        // Frequency map of required words
        unordered_map<string, int> need;
        for (const string& word : words) {
            need[word]++;
        }

        // Slide a window for each starting offset [0, w - 1]
        for (int offset = 0; offset < w; offset++) {
            unordered_map<string, int> seen;
            int left = offset;
            int count = 0;

            for (int right = offset; right + w <= n; right += w) {
                string word = s.substr(right, w);

                if (need.count(word)) {
                    seen[word]++;
                    count++;

                    // Shrink from the left if we have too many occurrences of `word`
                    while (seen[word] > need[word]) {
                        string leftWord = s.substr(left, w);
                        seen[leftWord]--;
                        count--;
                        left += w;
                    }

                    // All m words matched
                    if (count == m) {
                        ans.push_back(left);
                        string leftWord = s.substr(left, w);
                        seen[leftWord]--;
                        count--;
                        left += w;
                    }
                } else {
                    // Invalid word encountered: reset window
                    seen.clear();
                    count = 0;
                    left = right + w;
                }
            }
        }

        return ans;
    }
};