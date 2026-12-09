#include <bits/stdc++.h>
using namespace std;
/*
和前面的轻轨问题是一样的
从两边分别使用dijstra，中间枚举使用魔法的道路
*/
struct cmp{
    bool operator() (pair<int, int>& a, pair<int, int>& b) {
        return a.first > b.first;
    }
};

void dijstra(vector<vector<pair<int, int>>>& graph, vector<int>& dist, int u, int n) {
    vector<bool> S(n + 1, false);
    dist[u] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, cmp> que;
    //起点入队
    que.push({0, u});

    while(!que.empty()) {
        auto [Dist, u] = que.top(); que.pop();
        if(S[u]) continue;
        S[u] = true;

        //更新u的邻接顶点
        for(auto [v, weight] : graph[u]) {
            int newDist = dist[u] + weight;
            if(!S[v] && newDist < dist[v]) {
                dist[v] = newDist;
                que.push({newDist, v});
            }
        }
    }
}
int main() {
    int n, s, t, m;
    cin >> n >> s >> t >> m;
    vector<vector<pair<int, int>>> graph(n + 1);
    //出发点出发
    vector<int> distS(n + 1, INT_MAX);
    //终点出发
    vector<int> distT(n + 1, INT_MAX);
    for (int i = 0; i < m; ++i) {
        int a, b;
        int c;
        cin >> a >> b >> c;
        graph[a].push_back({b, c});
        graph[b].push_back({a, c});
    }

    dijstra(graph, distS, s, n);
    dijstra(graph, distT, t, n);

    int leastTime = INT_MAX;
    int use;
    //枚举每条边
    for(int i = 1; i <= n; i++) {
        for(auto [v, weight] : graph[i]) {
            //不可抵达
            if(distS[i] == INT_MAX || distT[v] == INT_MAX) {
                continue;
            }
            if(distS[i] + distT[v] < leastTime) {
                use = i;
                leastTime = distS[i] + distT[v];
            }
        }
    }

    cout << leastTime << " " << use;
    return 0;
}
