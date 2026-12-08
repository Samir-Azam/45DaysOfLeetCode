class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        if (n==1) return 1;
        // creating graph
        vector<vector<pair<int, int>>>adj(n);
        for (int i=0;i<roads.size();i++){
            int u = roads[i][0];
            int v = roads[i][1];
            int time = roads[i][2];

            adj[u].push_back({v, time});
            adj[v].push_back({u, time});
        }


        vector<long long>ways(n,0LL);
        vector<long long>time(n, LLONG_MAX);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>>pq;
        pq.push({0LL, 0});
        time[0] = 0;
        ways[0] = 1;
        while(!pq.empty()){
            int city = pq.top().second;
            long long city_time = pq.top().first;
            pq.pop();
            // if (city==n-1) break;
            for (auto intersections: adj[city]){
                int to_city = intersections.first;
                int time_to_reach = intersections.second;
                if (city_time+time_to_reach<time[to_city]){
                    pq.push({city_time+time_to_reach, to_city});
                    time[to_city] = city_time+time_to_reach;
                    ways[to_city] = ways[city];
                }else if (city_time+time_to_reach==time[to_city]){
                    ways[to_city] = ((ways[to_city] + ways[city]) % (long long) (1e9+7));
                }
            }
        }
        if (ways[n-1]==(0)) return -1;
        long long ans =  ((ways[n-1])%(long long)(1e9+7));
        return ans;
    }
};