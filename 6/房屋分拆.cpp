#include<bits/stdc++.h>
using namespace std;
/*一看就是构建哈夫曼树：找两个权值最小的合成一个大节点
最后返回根节点权值*/
struct cmp{
    //实现最小堆需要比较函数cmp
    bool operator() (int a, int b){
        //最小堆实现
        return a > b;
    }
};
int buildHaffTree(vector<int>& room) {
    //为空
    if(room.size() == 0) return 0;
    //优先队列,cmp决定是最小堆
    priority_queue<int, vector<int>, cmp> myQue;
    //入队
    for(int i = 0; i < room.size(); i++) {
        myQue.push(room[i]);
    }
    int val = 0;
    //开始建树
    while(myQue.size() > 1) {
        int a = myQue.top(); myQue.pop();
        int b = myQue.top(); myQue.pop();
        val += (a + b);
        myQue.push(a + b);
    }
    //返回堆顶
    return val;
}
int main() {
    int n; cin >> n;
    vector<int> room(n);
    for(int i = 0; i < n; i++) {
        cin >> room[i];
    }
    cout << buildHaffTree(room);
    return 0;
}