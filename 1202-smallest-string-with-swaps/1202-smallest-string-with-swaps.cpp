class Solution {
public:

    vector<int> parent;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a != b)
            parent[b] = a;
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        int n = s.size();

        // Step 1: Initialize DSU
        parent.resize(n);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Step 2: Create connected components
        for (auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 3: Group indices belonging to same component
        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        // Step 4: Build answer
        string ans = s;

        for (auto &group : groups) {

            vector<int> indices = group.second;
            vector<char> chars;

            // Get characters of this component
            for (int idx : indices) {
                chars.push_back(s[idx]);
            }

            // Smallest index gets smallest character
            sort(indices.begin(), indices.end());
            sort(chars.begin(), chars.end());

            for (int i = 0; i < indices.size(); i++) {
                ans[indices[i]] = chars[i];
            }
        }

        return ans;
    }
};