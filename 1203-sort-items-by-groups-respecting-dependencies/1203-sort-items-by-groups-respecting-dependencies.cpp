
class Solution {
public:
    vector<int> topologicalSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            order.push_back(node);

            for (int neigh : adj[node]) {
                indegree[neigh]--;

                if (indegree[neigh] == 0) {
                    q.push(neigh);
                }
            }
        }

        if (order.size() != adj.size()) {
            return {};
        }

        return order;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign a unique group to every ungrouped item
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Graphs for item-level and group-level dependencies
        vector<vector<int>> itemAdj(n);
        vector<vector<int>> groupAdj(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build both graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                itemAdj[prev].push_back(i);
                itemIndegree[i]++;

                // Add group dependency only if groups differ
                if (group[prev] != group[i]) {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort of groups
        vector<int> groupOrder =
            topologicalSort(groupAdj, groupIndegree);

        if (groupOrder.empty()) {
            return {};
        }

        // Topological sort of individual items
        vector<int> itemOrder =
            topologicalSort(itemAdj, itemIndegree);

        if (itemOrder.empty()) {
            return {};
        }

        // Store items belonging to each group in sorted order
        vector<vector<int>> orderedItems(m);

        for (int item : itemOrder) {
            orderedItems[group[item]].push_back(item);
        }

        // Construct final answer according to group order
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : orderedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};