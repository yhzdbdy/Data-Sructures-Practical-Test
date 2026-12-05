#include<bits/stdc++.h>
using namespace std;
/*
dijstra算法，算两遍，分别是从学校出发到火车站dx和火车站出发到学校dy
再枚举坐轻轨 总时间为dx[i] + w(i, j) + dy[y]
*/
struct cmp{
    bool operator() (pair<int, int>& a, pair<int, int>& b) {
        //堆顶元素最小
        return a.first > b.first;
    }
};
void dijstra(vector<vector<pair<int, int>>>& bus, vector<int>& dist, int n, int u) {
    vector<bool> S(n + 1, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, cmp> que;
    dist[u] = 0; que.push({0, u});
    while(!que.empty()) {
        auto [Dist, u] = que.top(); que.pop();
        if(S[u]) continue;
        //标记访问过
        S[u] = true;

        for(auto [v, weight] : bus[u]) {
            int newDist = dist[u] + weight;
            if(!S[v] && newDist < dist[v]) {
                dist[v] = newDist;
                que.push({newDist, v});
            }
        }
    }
}
int main() {
    int n, s, t;
    while(cin >> n >> s >> t) {
        //公交图
        vector<vector<pair<int, int>>> bus(n + 1);
        int m; cin >> m;
        int u, v, weight;
        for(int i = 0; i < m; i++) {
            cin >> u >> v >> weight;
            //无向图双向
            bus[u].push_back({v, weight});
            bus[v].push_back({u, weight});
        }
        //学校到火车站
        vector<int> distX(n + 1, INT_MAX);
        //火车站到学校
        vector<int> distY(n + 1, INT_MAX);
        dijstra(bus, distX, n, s);
        dijstra(bus, distY, n, t);

        int k; cin >> k;
        //轻轨图
        vector<vector<pair<int, int>>> train(n + 1);
        int from, to, price;
        for(int i = 0; i < k; i++) {
            cin >> from >> to >> price;
            train[from].push_back({to, price});
            train[to].push_back({from, price});
        }

        //直接坐bus时间
        int busTime = distX[t];
        //换乘站点
        int place;
        //是否换过轻轨
        bool has = false;
        //枚举每个轻轨线路
        for(int i = 1; i <= n; i++) {
            for(auto [b, c] : train[i]) {
                int time = distX[i] + c + distY[b];
                if(time < busTime) {
                    has = true;
                    busTime = time;
                    place = i;
                }
            }
        }
        if(has) {cout << busTime << '\n' << place << '\n';}
        else {cout << busTime << '\n' << "no metro" << '\n';}
    }
    return 0;
}