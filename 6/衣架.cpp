#include<bits/stdc++.h>
using namespace std;
/*依旧是并查集*/
class uinSet{
public:
    vector<int> parent;
    uinSet(int n) {
        parent.push_back(-1);
        for(int i = 1; i <= n; i++) {
            parent.push_back(i);
        }
    }
    //我们在这里进行优化
    int FDR(int x) {
        if(parent[x] != x) {
            //把沿途节点全都指向根
            parent[x] = FDR(parent[x]);
        }
        return parent[x];
    }
    void join(int x, int y) {
        parent[FDR(y)] = FDR(x);
    }
};

int main() {
    int T; cin >> T;
    for(int i = 0; i < T; i++) {
        int n, m; cin >> n >> m;
        uinSet uset(n);
        int x, y;
        for(int j = 0; j < m; j++) {
            cin >> x >> y;
            uset.join(y, x);
        }
        for(int i = 1; i <= n; i++) {
            cout << uset.FDR(i) << " ";
        }
        cout << '\n';
    }
    return 0;
}