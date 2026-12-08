#include<bits/stdc++.h>
using namespace std;
/*
对于每个顶点的路由器价格，
创建一个额外的顶点，到每个点的距离等于顶点的路由器价格
还可以顺便解决非联通图的最小支撑数问题
*/
struct cmp{
    bool operator() (pair<int, int>& a, pair<int, int>& b) {
        return a.first > b.first;
    }
};
int prim(vector<vector<pair<int, int>>>& gragh, int n) {
    vector<bool> S(n, false);
    //每个点到S集合的最小距离
    vector<int> lowCost(n, INT_MAX);
    //把虚拟顶点当成起点
    lowCost[n - 1] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, cmp> que;
    que.push({lowCost[n - 1], n - 1});
    int sum = 0;
    //标记选点个数
    int piont = 0;

    while(!que.empty()) {
        //取出没在集合里的最佳顶点
        auto [Lowcost, u] = que.top();que.pop();
        if(S[u]) continue;
        S[u] = true;
        sum += Lowcost;
        //选了n个点就直接退出
        if(++piont == n) break;

        //对u的邻接点更新
        for(auto [v, weight] : gragh[u]) {
            if(!S[v] && lowCost[v] > weight) {
                lowCost[v] = weight;
                que.push({weight, v});
            }
        }
    }
    return sum;
}
int main() {
    //输入时间优化
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, e;
    cin >> n >> e;
    vector<vector<pair<int, int>>> gragh(n + 1);
    int price;
    //对于顶点的价值，创建虚拟顶点保存到边里面
    for(int i = 0; i < n; i++) {
        cin >> price;
        gragh[n].push_back({i, price});
        gragh[i].push_back({n, price});
    }
    int x, y, cost;
    for(int i = 0; i < e; i++) {
        cin >> x >> y >> cost;
        gragh[x].push_back({y, cost});
        gragh[y].push_back({x, cost});
    }
    cout << prim(gragh, n + 1);
    return 0;
}