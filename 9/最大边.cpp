#include<bits/stdc++.h>
using namespace std;
/*
从a到b的最大边
我们用pre可以找到根节点
设置一个depth数组标记当前顶点的深度
两个顶点根据深度沿着pre往前走直到相遇，沿途找最大边
*/
struct cmp{
    bool operator() (pair<int, int>& a, pair<int, int>& b) {
        return a.first > b.first;
    }
};
void prim(vector<vector<pair<int, int>>>& gragh, vector<int>& lowCost, vector<int>& pre, vector<int>& depth, int n, int u) {
    lowCost[u] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, cmp> que;
    vector<bool> S(n + 1, false);
    que.push({0, u});
    int count = 0;

    while(!que.empty()) {
        auto [Lowcost, u] = que.top(); que.pop();
        if(S[u]) continue;
        S[u] = true;
        if(++count == n) break;

        //更新u的邻接顶点
        for(auto [v, weight] : gragh[u]) {
            if(!S[v] && lowCost[v] > weight) {
                lowCost[v] = weight;
                pre[v] = u;
                //当前深度是父顶点加一
                depth[v] = depth[u] + 1;

                //别忘了入队
                que.push({weight, v});
            }
        }
    }
}

int main() {
    int n, m; cin >> n >> m;
    vector<vector<pair<int, int>>> gragh(n + 1);
    int u, v, cost;
    for(int i = 0; i < m; i++) {
        cin >> u >> v >> cost;
        gragh[u].push_back({v, cost});
        gragh[v].push_back({u, cost});
    }
    vector<int> lowCost(n + 1, INT_MAX);
    vector<int> pre(n + 1, -1);
    vector<int> depth(n + 1, 0);

    prim(gragh, lowCost, pre, depth, n, 1);

    int t; cin >> t;
    int a, b;
    for(int i = 0; i < t; i++) {
        cin >> a >> b;
        int bigPath = 0;
        //让他们深度相同
        int deptha = depth[a];
        int depthb = depth[b];
        while(deptha < depthb) {
            //更新最大路径
            if(bigPath < lowCost[b]) {
                bigPath = lowCost[b];
            }
            //向前走
            b = pre[b];
            depthb--;
        }
        while(deptha > depthb) {
            //更新最大路径
            if(bigPath < lowCost[a]) {
                bigPath = lowCost[a];
            }
            //向前走
            a = pre[a];
            deptha--;
        }
        //现在深度相同，同时向前走直到相遇
        while(a != b) {
            bigPath = max(bigPath, lowCost[a]);
            bigPath = max(bigPath, lowCost[b]);
            a = pre[a];
            b = pre[b];
        }
        cout << bigPath << '\n';
    }
    return 0;
}