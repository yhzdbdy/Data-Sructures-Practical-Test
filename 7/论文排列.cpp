#include<bits/stdc++.h>
using namespace std;
//拓扑排序
//我们看的是能不能找到唯一的拓扑序列，没必要创建序列
int topu(vector<vector<int>>& Adj, int n, vector<int>& indegree) {
    //栈，把入度为0的放进去
    stack<int> st;
    for(int i = 1; i <= n; i++) {
        if(indegree[i] == 0) {
            st.push(i);
        }
    }

    //返回，默认可以创建唯一的序列
    int ans = 1;
    //创建topu序列
    for(int i = 1; i <= n; i++) {
        if(st.size() == 0) {
            return 0;
        }
        else if(st.size() > 1) {
            //不能直接返回，后面可能不联通
            ans = 2;
        }
        int u = st.top(); st.pop();
        //遍历这个点的边，他们的入度减一
        for(int v : Adj[u]) {
            if(--indegree[v] == 0) {
                //入栈
                st.push(v);
            }
        }
    }
    return ans;
}
int main() {
    int m, n;
    while(cin >> n >> m) {
        vector<vector<int>> Adj(n + 1, vector<int>());
        vector<int> indegree(n + 1, 0);
        int from, to;
        for(int i = 0; i < m; i++) {
            cin >> from >> to;
            Adj[from].push_back(to);
            indegree[to]++;
        }
        cout << topu(Adj, n, indegree) << '\n';
    }
    return 0;
}