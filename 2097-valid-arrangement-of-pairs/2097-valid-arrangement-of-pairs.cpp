class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> indegree, outdegree;

        // Build directed graph
        for (auto &p : pairs) {
            int u = p[0], v = p[1];

            adj[u].push_back(v);
            outdegree[u]++;
            indegree[v]++;
        }

        // Find starting node of Eulerian path
        int start = pairs[0][0];

        for (auto &[node, degree] : outdegree) {
            if (degree - indegree[node] == 1) {
                start = node;
                break;
            }
        }

        // Hierholzer's Algorithm
        vector<int> path;
        stack<int> st;
        st.push(start);

        while (!st.empty()) {
            int node = st.top();

            if (!adj[node].empty()) {
                int next = adj[node].back();
                adj[node].pop_back();
                st.push(next);
            }
            else {
                path.push_back(node);
                st.pop();
            }
        }

        // Reverse the Eulerian path
        reverse(path.begin(), path.end());

        // Construct answer from consecutive vertices
        vector<vector<int>> ans;

        for (int i = 1; i < path.size(); i++) {
            ans.push_back({path[i - 1], path[i]});
        }

        return ans;
    }
};