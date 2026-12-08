#include<bits/stdc++.h>
using namespace std;
//计算是否联通Gk[i][j] 是否联通取决于Gk-1[i][j]联通或者Gk-1[i][k] && Gk-1[k][j]联通
void washall(vector<vector<bool>>& G, int n) {
    for(int k = 1; k <= n; k++) {
        for(int i = 1; i <= n; i++) {
            for(int j = 1; j <= n; j++) {
                G[i][j] = G[i][j] || (G[i][k] && G[k][j]);
            }
        }
    }
}
//计算强联通分量
int SCC(vector<vector<bool>>& G, int n) {
    //scc[i] 表示i在scc[i]里面,初始化都在0里面
    vector<int> scc(n + 1, 0);
    int t = 0;

    //遍历所有点
    for(int i = 1; i <= n; i++) {
        //当前点还没有加入联通分量
        if(scc[i] == 0) {
            scc[i] == ++t;

            //看其他所有点是否和它联通
            for(int j = 1; j <= n; j++) {
                //未加入任何一个分量并且两个相互可以抵达
                if(scc[j] == 0 && G[i][j] && G[j][i]) {
                    scc[j] = t;
                }
            }
        }
    }
    return t;
}
int main() {
    int T; cin >> T;
    for(int i = 0; i < T; i++) {
        int n; cin >> n;
        vector<vector<bool>> gragh(n + 1, vector<bool>(n + 1, false));
        int v; int u = 1;
        while(u <= n) {
            cin >> v;
            if(v == 0) {
                u++;
                continue;
            }
            gragh[u][v] = true;
        }
        washall(gragh, n);
        cout << SCC(gragh, n) << '\n';
    }
    return 0;
}