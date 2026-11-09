
class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {

        set<int> available;

        for(int i = 0; i < k; i++){
            available.insert(i);
        }

        // {finishing time, server ID}
        priority_queue<
            pair<long long, int>,
            vector<pair<long long, int>>,
            greater<pair<long long, int>>
        > busy;

        vector<int> count(k, 0);

        for(int i = 0; i < arrival.size(); i++){

            // Step 1: Release completed servers
            while(!busy.empty() && busy.top().first <= arrival[i]){

                int server = busy.top().second;

                busy.pop();

                available.insert(server);
            }

            // All servers are busy
            if(available.empty()){
                continue;
            }

            // Step 2: Find preferred server
            int preferred = i % k;

            auto it = available.lower_bound(preferred);

            int server;

            if(it == available.end()){
                server = *available.begin();
            }
            else{
                server = *it;
            }

            // Step 3: Assign request
            available.erase(server);

            count[server]++;

            long long finishTime = (long long)arrival[i] + load[i];

            busy.push({finishTime, server});
        }

        // Step 4: Find busiest servers
        int maxi = *max_element(count.begin(), count.end());

        vector<int> ans;

        for(int i = 0; i < k; i++){
            if(count[i] == maxi){
                ans.push_back(i);
            }
        }

        return ans;
    }
};