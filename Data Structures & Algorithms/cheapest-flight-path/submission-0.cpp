class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        unordered_map<int, vector<pair<int, int>>> adj;
        for(auto &it: flights){
            int u = it[0];
            int v = it[1];
            int wt = it[2];
            adj[u].push_back({v, wt});
        }
        queue<pair<int, int>> q;
        vector<int> dist(n, INT_MAX);
        dist[src] = 0;
        q.push({src, 0});
        int steps = 0;
        while(!q.empty() && steps<=k){
            int size = q.size();
            while(size--){
                int u = q.front().first;
                int wt = q.front().second;
                q.pop();
                for(auto &child: adj[u]){
                    int v = child.first;
                    int cost = child.second;
                    if(dist[v] > wt+cost){
                        dist[v] = wt+cost;
                        q.push({v, wt+cost});
                    }
                }
            }
            steps++;
        }
        if(dist[dst]==INT_MAX) return -1;
        return dist[dst];
    }
};
