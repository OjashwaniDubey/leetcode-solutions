class Solution {
public:
    int timer = 0;
    vector<int> tin, tout, depth, bit;
    vector<vector<int>> up;
    vector<vector<int>> adj;

    void dfs(int u, int p, int d) {
        tin[u] = ++timer;
        depth[u] = d;
        up[u][0] = p;

        for (int j = 1; j < (int)up[u].size(); j++) {
            up[u][j] = up[up[u][j - 1]][j - 1];
        }

        for (int v : adj[u]) {
            if (v != p) {
                dfs(v, u, d + 1);
            }
        }

        tout[u] = ++timer;
    }

    void updateBIT(int idx, int val) {
        while (idx < (int)bit.size()) {
            bit[idx] ^= val;
            idx += idx & -idx;
        }
    }

    int queryBIT(int idx) {
        int res = 0;

        while (idx > 0) {
            res ^= bit[idx];
            idx -= idx & -idx;
        }

        return res;
    }

    int getMask(int u) {
        return queryBIT(tin[u]);
    }

    int lca(int u, int v) {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }

        int LOG = up[u].size();

        for (int j = LOG - 1; j >= 0; j--) {
            if (depth[u] - (1 << j) >= depth[v]) {
                u = up[u][j];
            }
        }

        if (u == v) {
            return u;
        }

        for (int j = LOG - 1; j >= 0; j--) {
            if (up[u][j] != up[v][j]) {
                u = up[u][j];
                v = up[v][j];
            }
        }

        return up[u][0];
    }

    vector<bool> palindromePath(
        int n,
        vector<vector<int>>& edges,
        string s,
        vector<string>& queries
    ) {
        timer = 0;

        adj.assign(n, {});
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        tin.assign(n, 0);
        tout.assign(n, 0);
        depth.assign(n, 0);

        int LOG = 1;
        while ((1 << LOG) <= n) {
            LOG++;
        }

        up.assign(n, vector<int>(LOG, 0));

        // Build Euler tour and LCA table.
        dfs(0, 0, 0);

        // Initialize Fenwick tree.
        bit.assign(timer + 1, 0);

        for (int u = 0; u < n; u++) {
            int mask = 1 << (s[u] - 'a');

            updateBIT(tin[u], mask);
            updateBIT(tout[u], mask);
        }

        vector<bool> ans;

        for (string& q : queries) {
            stringstream ss(q);
            string type;
            int u, v;

            ss >> type >> u;

            if (type == "update") {
                char c;
                ss >> c;

                int oldMask = 1 << (s[u] - 'a');
                int newMask = 1 << (c - 'a');

                if (oldMask != newMask) {
                    int change = oldMask ^ newMask;

                    updateBIT(tin[u], change);
                    updateBIT(tout[u], change);

                    s[u] = c;
                }
            } else {
                ss >> v;

                int w = lca(u, v);

                int maskU = getMask(u);
                int maskV = getMask(v);

                // Include the LCA exactly once.
                int pathMask = maskU ^ maskV
                             ^ (1 << (s[w] - 'a'));

                ans.push_back(
                    (pathMask & (pathMask - 1)) == 0
                );
            }
        }

        return ans;
    }
};