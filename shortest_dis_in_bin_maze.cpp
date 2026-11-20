class Solution {
  public:
    int shortestPath(vector<vector<int>> &mat, vector<int> &src, vector<int> &dest) {
        int n = mat.size();
        int m = mat[0].size();
        
        if(mat[src[0]][src[1]] == 0 || mat[dest[0]][dest[1]] == 0) return -1;
        if(src[0] == dest[0] && src[1] == dest[1]) return 0;
        
        vector<vector<int>> dist(n, vector<int>(m, 1e9));
        
        queue<pair<int,pair<int,int>>> q;
        
        dist[src[0]][src[1]] = 0;
        q.push({0, {src[0], src[1]}});
        
        int drow[] = {-1, 0, 1, 0};
        int dcol[] = {0, 1, 0, -1};
        
        while(!q.empty()){
            auto node = q.front();
            q.pop();
            
            int dis = node.first;
            int r = node.second.first;
            int c = node.second.second;
            
            for(int i = 0;i < 4;i++){
                int nrow = r + drow[i];
                int ncol = c + dcol[i];
                
                if(nrow >= 0 && ncol >= 0 && nrow < n && ncol < m && mat[nrow][ncol] == 1 && 
                    dis + 1 < dist[nrow][ncol]){
                    dist[nrow][ncol] = dis + 1;
                    if(nrow == dest[0] && ncol == dest[1]) return dis + 1;
                    q.push({dis + 1, {nrow, ncol}});
                }
            }
        }
        return -1;
    }
};
