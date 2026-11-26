#include<bits/stdc++.h>
using namespace std;
//使用vector容器代替邻接表

void DFS(vector<vector<int>>& Adj, int v, vector<bool>& visited) {
    //访问当前点
    cout << v << " ";
    visited[v] = true;

    //横向遍历v的所有边
    for(int u : Adj[v]) {
        //进入递归有条件，不需要显示的终止条件
        if(!visited[u]) {
            DFS(Adj, u, visited);
        }
    }
}
int main() {
    int n, e; cin >> n >> e;
    //邻接表
    vector<vector<int>> Adj(n, vector<int>());
    //标记是否访问过
    vector<bool> visited(n, false);
    int from, to;
    for(int i = 0; i < e; i++) {
        cin >> from >> to;
        Adj[from].push_back(to);
    }
    //对每个Adj排序
    for(int i = 0; i < n; i++) {
        sort(Adj[i].begin(), Adj[i].end(), [](const int a,const int b) {
            //递增排序
            return a < b;
        });
    }

    //可能不联通，要遍历每个点
    for(int i = 0; i < n; i++) {
        if(!visited[i]) {
            DFS(Adj, i, visited);
        }
    }
}