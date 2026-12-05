#include<bits/stdc++.h>
using namespace std;
//floyd算法,Dk[i][j] =min ( Dk-1[i][j], Dk-1[i][k] + Dk-1[k][j])
void Floyd(vector<vector<int>>& gragh, int n) {
    //这里不需要还原路径，省略path
    for(int k = 0; k < n; k++) {
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n ; j++) {
                if(gragh[i][k] < INT_MAX && gragh[k][j] < INT_MAX) {
                    //从i经过k到j比现在直接从i到j要近
                    if(gragh[i][j] > gragh[i][k] + gragh[k][j]) {
                        gragh[i][j] = gragh[i][k] + gragh[k][j];
                    }
                }
            }
        }
    }
} 
//寻找最佳仓库
int findBest(vector<vector<int>>& gragh, int n) {
    int best = INT_MAX;
    int ret;
    for(int u = 0; u < n; u++) {
        int ans = 0;
        for(int v = 0; v < n; v++) {
            if(u == v) continue;
            ans += gragh[u][v];
        }
        if(best > ans) {
            best = ans;
            ret = u;
        }
    }
    return ret;
}
int main() {
    int n, e;
    while(cin >> n >> e) {
        //邻接矩阵
        vector<vector<int>> gragh(n, vector<int>(n, INT_MAX));
        int u, v, weight;
        for(int i = 0; i < e; i++) {
            cin >> u >> v >> weight;
            gragh[u][v] = weight;
            gragh[v][u] = weight;
        }
        Floyd(gragh, n);
        cout << findBest(gragh, n) << '\n';
    }
    return 0;
}