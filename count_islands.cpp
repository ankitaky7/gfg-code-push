class DisjointSet {
    public: 
    vector<int> parent, size;
    DisjointSet(int n){
        parent.resize(n+1);
        size.resize(n+1,1);
        for(int i=0;i<n;i++){
            parent[i] = i;
        }
    }

    int findUPar(int node){
        if(parent[node] == node){
            return node;
        }
    return parent[node] = findUPar(parent[node]);
    }

    void unionBySize(int u, int v){
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u == ulp_v) return;
        if(size[ulp_u] < size[ulp_v]){
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }else{
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    } 
};
class Solution {
  public:
    int countIslands(vector<vector<char>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        
        DisjointSet ds(n * m);
        
        int drow[] = {-1,-1,-1,0,0,1,1,1};
        int dcol[] = {-1,0,1,-1,1,-1,0,1};
        
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid[i][j] == 'L'){
                    
                    int node = i * m + j;
                    
                    for(int k=0;k<8;k++){
                        int nrow = i + drow[k];
                        int ncol = j + dcol[k];
                        
                        if(nrow >= 0 && nrow < n && ncol >= 0 && ncol < m && grid[nrow][ncol] == 'L'){
                            int adjNode = nrow * m + ncol;
                            ds.unionBySize(node, adjNode);
                        }
                    }
                }
            }
        }
        
        // count the number of components
        int connectedCompo = 0;
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid[i][j] == 'L'){
                    int node = i * m + j;
                    
                    if(ds.findUPar(node) == node) connectedCompo++;
                    
                }
            }
        }
        return connectedCompo;
    }
};