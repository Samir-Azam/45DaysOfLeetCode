class Solution {
public:
    vector<int> dijakstra(int n, int src, vector<vector<pair<int, int>>>& adj){
        vector<int>distance(n, 1e5);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>>pq;
        pq.push({0, src});
        distance[src] = 0;

        while(!pq.empty()){
            auto curr = pq.top(); pq.pop();
            int cost = curr.first;
            int node = curr.second;
            if (distance[node]==INT_MAX || cost>distance[node]) continue;
            for (auto adjacents: adj[node]){
                int adjacent_ele = adjacents.first;
                int adjacent_ele_wt = adjacents.second;
                int new_weight = cost+adjacent_ele_wt;
                if (new_weight<distance[adjacent_ele]){
                    distance[adjacent_ele] = new_weight;
                    pq.push({new_weight, adjacent_ele});
                }
            }
        }

        return distance;

    }
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<pair<int, int>>>adj(n);
        for (int i=0;i<edges.size();i++){
            int from = edges[i][0];
            int to = edges[i][1];
            int weight = edges[i][2];

            adj[from].push_back({to, weight});
            adj[to].push_back({from, weight});
        }

        int minCount = INT_MAX;
        int ans = -1;

        for (int i=0;i<n;i++){
            vector<int>shortest_distance = dijakstra(n, i, adj);
            int count = 0;
            for (int i=0;i<n;i++){
                if (shortest_distance[i]<=distanceThreshold) count++;
            }
            if (count<=minCount){
                minCount = count;
                ans = i;
            }
        }
        return ans;
    }
};