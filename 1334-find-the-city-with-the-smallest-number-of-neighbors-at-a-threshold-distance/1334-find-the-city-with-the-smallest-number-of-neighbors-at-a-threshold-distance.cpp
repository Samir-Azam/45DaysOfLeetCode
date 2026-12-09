class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<int>>cost(n, vector<int>(n,INT_MAX));
        // initial configuration

        // make diagonals 0

        for (int i=0;i<n;i++){
            cost[i][i]=0;
        }

        for (int i=0;i<edges.size();i++){
            int from = edges[i][0];
            int to = edges[i][1];
            int weight = edges[i][2];
            cost[from][to] = weight;
            cost[to][from] = weight;
        }

        for (int k=0;k<n;k++){
            for (int i=0;i<n;i++){
                for (int j=0;j<n;j++){
                    if (cost[i][k]!=INT_MAX && cost[k][j]!=INT_MAX)
                        cost[i][j] = min(cost[i][j], cost[i][k]+cost[k][j]);
                }
            }
        }
        int minCount = INT_MAX;
        int ans = -1;
        for (int i=0;i<n;i++){
            int count = 0;
            for (int j=0;j<n;j++){
                if (cost[i][j]<=distanceThreshold) count++;
            }
            if (count<=minCount){
                minCount = count;
                ans = i;
            }
        }
        return ans;
    }
};