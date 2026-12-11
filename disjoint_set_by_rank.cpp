class MyDSU {
    // define your DSU
    vector<int> rank, parent;

  public:
    MyDSU(int n) {
        // code here
        rank.resize(n+1, 0);
        parent.resize(n+1);
        for(int i=0;i<=n;i++){
            parent[i] = i;
        }
    }

    int find(int x) {
        // code here
        if(x == parent[x])
            return x;
        return parent[x] = find(parent[x]);
    }
    
    void unionSet(int x, int y) {
        // code here
        int ulp_u = find(x);
        int ulp_v = find(y);
        if(ulp_u == ulp_v) return;
        
        if(rank[ulp_u] < rank[ulp_v]){
            parent[ulp_u] = ulp_v;
        }else if(rank[ulp_u] > rank[ulp_v]){
            parent[ulp_v] = ulp_u;
        }else{
            parent[ulp_u] = ulp_v;
            rank[ulp_v]++;
        }
    }
};