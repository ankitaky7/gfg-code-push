class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {
        priority_queue<pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>>pq;
        
        int v = adj.size();
        vector<int>vis(v, 0);
        int sum = 0;
        
        // wt, node [Note: if asked to return the mst than plz store parent node]
        pq.push({0,0});
        while(!pq.empty()){
            auto it = pq.top();
            pq.pop();
            
            int wt = it.first;
            int node = it.second;
            
            if(vis[node] == 1) continue;
            sum += wt;
            vis[node] = 1;
            
            for(auto it: adj[node]){
                int adjNode = it[0];
                int adjWt = it[1];
                if(vis[node] != 0){
                    pq.push({adjWt,adjNode});
                }
            }
        }
        return sum;
    }
};