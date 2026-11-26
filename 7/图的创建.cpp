#include<bits/stdc++.h>
using namespace std;
//前叉法
class Edge{
public:
    //邻接顶点
    int ver;
    //指向下一个边
    Edge* next;
    //权值
    int weight;
    //初始化这条边
    Edge(int ver, int weight, Edge* p) : ver(ver), weight(weight), next(p){

    }
};

//遍历
void BFS(vector<Edge*>& Adj, int n) {
    //依次找0 - n-1 顶点
    for(int i = 0; i < n; i++) {
        //这个顶点有边
        if(Adj[i] != nullptr) {
            cout << i << ":";
            Edge* cur = Adj[i];
            //用来排序
            vector<Edge*> edges;
            //遍历1所有的边
            while(cur != nullptr) {
                edges.push_back(cur);
                cur = cur -> next;
            }
            //排序
            sort(edges.begin(), edges.end(), [](const Edge* a, const Edge* b) {
                //递增排序
                return a -> ver < b -> ver;
            });
            for(Edge* edge : edges) {
                cout << "(" << i << "," << edge -> ver << "," << edge -> weight << ")";
            }
            cout << '\n';
        }
    }
}
int main() {
    int n, m; cin >> n >> m;
    //初始化边数组，初始状态下每个边都是nullptr
    vector<Edge*> Adj(n, 0);
    int from, to, cost;
    for(int i = 0; i < m; i++){
        cin >> from >> to >> cost;
        //这条边重点是to，顶点的下一条边是原来的Adj[from]
        Edge* newEdge = new Edge(to, cost, Adj[from]);
        //头插法，即from的第一条边是最后创建的
        Adj[from] = newEdge;
    }
    BFS(Adj, n);
    return 0;
}