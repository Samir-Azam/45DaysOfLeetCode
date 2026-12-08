class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int, int>>>adj(n);

        for (int i = 0; i<flights.size(); i++){
            adj[flights[i][0]].push_back({flights[i][1], flights[i][2]});
        }
        // k, node, distance
        vector<int>distance(n, 1e5);
        queue<pair<int, pair<int, int>>>q;
        q.push({-1, {src, 0}});
        distance[src] = 0;

        while(!q.empty()){
            auto it = q.front(); q.pop();
            int curr_city = it.second.first;
            int stop = it.first;
            int price = it.second.second;

            for (auto city: adj[curr_city]){
                int city_price = city.second;
                int to_city = city.first;
                if (price+city_price<distance[to_city] && stop<k){
                    distance[to_city] = price+city_price;
                    q.push({stop+1, {to_city, price+city_price}});
                }
            }
        }
        if (distance[dst]==1e5) return -1;
        return distance[dst];
    }
};