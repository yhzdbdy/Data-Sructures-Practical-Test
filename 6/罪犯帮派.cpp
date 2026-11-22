#include<bits/stdc++.h>
using namespace std;
/*一看就是使用并查集*/

class uinSet{
public:
    vector<int> parant;
    int count;
    uinSet(int n) {
        parant.push_back(-1);
        for(int i = 1; i <= n; i++) {
            parant.push_back(i);
        }
    }
    //查找共同祖先
    int FDR(int x) {
        if(parant[x] == x) {
            return x;
        }
        return FDR(parant[x]);
    }
    void join(int x, int y) {
        //y的祖先的祖先变成x的祖先
        parant[FDR(y)] = FDR(x);
    }
};
void initSet(uinSet& uset, int m) {
    int x, y;
    for(int i = 0; i < m; i++) {
        cin >> x >> y;
        uset.join(x, y);
    }
}
void find(uinSet& uset, int q, int n) {
    int x, y;
    for(int i = 0; i < q; i++) {
        cin >> x >> y;
        if(uset.FDR(x) == uset.FDR(y)) {
            cout << "In the same gang." << '\n';
        }
        else {
            cout << "In different gangs." << '\n';
        }
    }

    int count = 0;
    for(int i = 1; i <= n; i++) {
        if(uset.FDR(i) == i) {
            count++;
        }
    }
    cout << count;
}
int main() {
    int n, m, q;
    cin >> n >> m >> q;
    //初始化
    uinSet uset(n);
    initSet(uset, m);
    //查询
    find(uset, q, n);
    return 0;
}