
class Solution {
public:
    vector<int> last;
    vector<int> answer;
    vector<vector<int>> adj;

    void dfs(int node, string &s, vector<int>& newParent) {
        int ch = s[node] - 'a';

        int prev = last[ch];

        if (prev != -1) {
            newParent[node] = prev;
        }

        last[ch] = node;

        for (int child : adj[node]) {
            dfs(child, s, newParent);
        }

        last[ch] = prev;
    }

    int dfsSize(int node, vector<vector<int>>& newAdj) {
        int sz = 1;

        for (int child : newAdj[node]) {
            sz += dfsSize(child, newAdj);
        }

        answer[node] = sz;
        return sz;
    }

    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();

        // Reset all member variables
        last.assign(26, -1);
        answer.assign(n, 0);
        adj.assign(n, {});

        vector<int> newParent = parent;

        // Build original tree
        for (int i = 1; i < n; i++) {
            adj[parent[i]].push_back(i);
        }

        // Find new parents using ORIGINAL tree
        dfs(0, s, newParent);

        // Build modified tree
        vector<vector<int>> newAdj(n);

        for (int i = 1; i < n; i++) {
            newAdj[newParent[i]].push_back(i);
        }

        // Calculate subtree sizes
        dfsSize(0, newAdj);

        return answer;
    }
};