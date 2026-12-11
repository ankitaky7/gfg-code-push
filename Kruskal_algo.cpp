class MyDSU {
    // define your DSU
    vector<int> size, parent;

  public:
    MyDSU(int n) {
      // code here
      size.resize(n + 1, 1);
      parent.resize(n + 1);
      for (int i = 0; i <= n; i++) {
        parent[i] = i;
      }
    }

    int find(int x) {
      // code here
      if (x == parent[x])
        return x;
      return parent[x] = find(parent[x]);
    }

    void unionSet(int x, int y) {
      // code here
      int ulp_u = find(x);
      int ulp_v = find(y);
      if (ulp_u == ulp_v)
        return;

      if (size[ulp_u] < size[ulp_v]) {
        parent[ulp_u] = ulp_v;
        size[ulp_v] += size[ulp_u];
      } else {
        parent[ulp_v] = ulp_u;
        size[ulp_u] += size[ulp_v];
      }
    }
};

class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {
        int V = adj.size();
        vector<pair<int,pair<int,int>>>edges;
        for(int i=0;i<V;i++){
            for(auto it: adj[i]){
                int adjNode = it[0];
                int wt = it[1];
                int node = i;
                
                edges.push_back({wt,{node,adjNode}});
            }
        }
        MyDSU ds(V);
        sort(edges.begin(), edges.end());
        int mstWt = 0;
        
        for(auto it: edges){
            int wt = it.first;
            int u = it.second.first;
            int v = it.second.second;
            
            if(ds.find(u) != ds.find(v)){
                mstWt += wt;
                ds.unionSet(u,v);
            }
        }
        return mstWt;
    }
};