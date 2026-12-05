#include<bits/stdc++.h>
using namespace std;

bool buildVe(vector<vector<pair<int, int>>>& gragh, int n, vector<int>& topu, vector<int>& ve, vector<int>& indegree) {
    stack<int> st;
    //拓扑排序同时计算最早发生时间
    for(int i = 1; i <= n; i++) {
        if(indegree[i] == 0) {
            st.push(i);
            //起点，最早发生时间是0
            ve[i] = 0;
        }
    }
    for(int i = 1; i <= n; i++) {
        if(st.empty()) {
            cout << "unworkable project" << '\n';
            return false;
        }
        int u = st.top(); st.pop();
        topu[i] = u;
        for(auto [v, weight] : gragh[u]) {
            if(--indegree[v] == 0) {
                st.push(v);
            }
            //更新下一个顶点的最早发生时间
            if(ve[u] + weight > ve[v]) {
                //各个来源的最大值
                ve[v] = ve[u] + weight;
            }
        }
    }
    return true;
}
void buildVl(vector<vector<pair<int, int>>>& gragh, int n, vector<int>& topu, vector<int>& ve, vector<int>& vl) {
    for(int i = 1; i <= n; i++) {
        //初始化全都是汇点的最早（最晚时间）
        vl[i] = ve[topu[n]];
    }
    //按照拓扑逆序
    for(int i = n; i >= 1; i--) {
        int u = topu[i];
        for(auto [v, weight] : gragh[u]) {
            //vl[v] - weight 的最小值
            if(vl[v] - weight < vl[u]) {
                vl[u] = vl[v] - weight;
            }
        }
    }
}
//输出关键路径，ve和vl相同
void coutPath(int n, vector<int>& vl, vector<int>& ve, vector<vector<pair<int, int>>>& gragh) {
    cout << ve[n] << '\n';
    for(int u = 1; u <= n; u++) {
        for(auto [v, weight] : gragh[u]) {
            if(ve[u] == vl[v] - weight) {
                cout << u << "->" << v << '\n';
            }
        }
    }
}

int main() {
    int n, e;
    while(cin >> n >> e) {
        //存储邻接表
        vector<vector<pair<int, int>>> gragh(n + 1);
        //每个顶点的入度
        vector<int> indegree(n + 1, 0);
        int u, v, weight;
        for(int i = 0; i < e; i++) {
            cin >> u >> v >> weight;
            gragh[u].push_back({v, weight});
            indegree[v]++;
        }
        //按照v的顺序排序
        for(int u = 1; u <= n; u++) {
            //对每个u的v按照递增顺序排序
            sort(gragh[u].begin(), gragh[u].end(), [](const pair<int, int>& a, const pair<int, int>& b) {
                return a.first < b.first;
            });
        }
        //拓扑序列
        vector<int> topu(n + 1);
        //最早发生时间
        vector<int> ve(n + 1);
        //最晚发生时间
        vector<int> vl(n + 1);
        if(!buildVe(gragh, n, topu, ve, indegree)) continue;
        buildVl(gragh, n, topu, ve, vl);
        coutPath(n, vl, ve, gragh);
    }
    return 0;
}