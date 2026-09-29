class Solution {
public:
    vector<int> shortestAlternatingPaths(
        int n,
        vector<vector<int>>& redEdges,
        vector<vector<int>>& blueEdges
    ) {
        
        // 0 -> red
        // 1 -> blue
        vector<vector<int>> red(n);
        vector<vector<int>> blue(n);

        // Build adjacency lists
        for (auto &e : redEdges) {
            red[e[0]].push_back(e[1]);
        }

        for (auto &e : blueEdges) {
            blue[e[0]].push_back(e[1]);
        }

        // dist[node][lastColor]
        vector<vector<int>> dist(n, vector<int>(2, -1));

        // Queue: {node, lastColor}
        queue<pair<int, int>> q;

        // We can start with either color
        dist[0][0] = 0;   // pretend last edge was red
        dist[0][1] = 0;   // pretend last edge was blue

        q.push({0, 0});
        q.push({0, 1});

        while (!q.empty()) {

            auto [node, lastColor] = q.front();
            q.pop();

            int nextColor = 1 - lastColor;

            // If last edge was RED,
            // next edge must be BLUE.
            if (nextColor == 1) {

                for (int next : blue[node]) {

                    if (dist[next][1] == -1) {

                        dist[next][1] = dist[node][0] + 1;

                        q.push({next, 1});
                    }
                }
            }

            // If last edge was BLUE,
            // next edge must be RED.
            else {

                for (int next : red[node]) {

                    if (dist[next][0] == -1) {

                        dist[next][0] = dist[node][1] + 1;

                        q.push({next, 0});
                    }
                }
            }
        }

        vector<int> answer(n);

        for (int i = 0; i < n; i++) {

            if (dist[i][0] == -1) {
                answer[i] = dist[i][1];
            }
            else if (dist[i][1] == -1) {
                answer[i] = dist[i][0];
            }
            else {
                answer[i] = min(dist[i][0], dist[i][1]);
            }
        }

        return answer;
    }
};