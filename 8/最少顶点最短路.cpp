#include<bits/stdc++.h>
using namespace std;
struct cmp{
    bool operator() (pair<int, int>& a, pair<int, int>& b){
        //堆顶最小
        return a.first > b.first;
    }
};
void Dijstra(vector<vector<pair<int, int>>>& gragh, vector<int>& pre, vector<int>& cnt, int n) {
    //每个点到原点的路径长度
    vector<int> dist(n, INT_MAX);
    //是否在集合里面
    vector<bool> S(n, false);
    dist[0] = 0;
    //堆优化
    priority_queue<pair<int, int>, vector<pair<int, int>>, cmp> que;
    que.push({dist[0], 0});

    while(!que.empty()) {
        //找到当前距离最小的点
        auto [Dist, u] = que.top(); que.pop(); 
        //不能在S里面
        if(S[u]) continue;
        S[u] = true;
        for(auto [v, weight] : gragh[u]) {
            //更新这个点的边
            int newDist = dist[u] + weight;
            int newCnt = cnt[u] + 1;
            //等于的话，比较当前边的长度，选少的
            if(!S[v] && (newDist < dist[v] || (newDist == dist[v] && newCnt < cnt[v]))) {
                dist[v] = newDist;
                cnt[v] = newCnt;
                pre[v] = u;
                que.push({newDist, v});
            }
        }
    }
}

int main() {
    int n, e;
    cin >> n >> e;
    vector<vector<pair<int, int>>> gragh(n);
    //上一个点
    vector<int> pre(n, -1);
    //当前最短路径到这个点经过多少个点
    vector<int> cnt(n, 0);
    int u, v, weight;
    for(int i = 0; i < e; i++) {
        cin >> u >> v >> weight;
        gragh[u].push_back({v, weight});
    }
    Dijstra(gragh, pre, cnt, n);
    //输出路径
    for(int v = 1; v < n; v++) {
        //去除不可到达点  !!!!!
        if(pre[v] == -1) continue;
        //存储路径，倒着输出
        vector<int> path(1, v);
        int u = pre[v];
        while(u != 0) {
            path.push_back(u);
            u = pre[u];
        }
        cout << 0;
        for(int i = path.size() - 1; i >= 0; i--) {
            cout << "->" << path[i];
        }
        cout << '\n';
    }
    return 0;
}