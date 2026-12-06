#include<bits/stdc++.h>
using namespace std;

/*
负权图，floyd算法
Dk[i][j] =min ( Dk-1[i][j], Dk-1[i][k] + Dk-1[k][j])
*/
void Floyd(vector<vector<int>>& gragh, int n) {
    for(int k = 0; k < n; k++) {
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                if(gragh[i][k] != INT_MAX && gragh[k][j] != INT_MAX) {
                    if(gragh[i][k] + gragh[k][j] < gragh[i][j]) {
                        gragh[i][j] = gragh[i][k] + gragh[k][j];
                    }
                }
            }
        }
    }
}

int main() {
    int n, e, m;
    while(cin >> n >> e >> m) {
        vector<vector<int>> gragh(n, vector<int>(n, INT_MAX));
        int a, b, c;
        for(int i = 0; i < e; i++) {
            cin >> a >> b >> c;
            gragh[a][b] = c;
        }
        //记得初始要把到自己的路设置为0  ！！！
        for(int i = 0; i < n; i++) {
            gragh[i][i] = 0;
        }
        Floyd(gragh, n);
        vector<pair<int, int>> check;
        int x, y;
        for(int i = 0; i < m; i++) {
            cin >> x >> y;
            check.push_back({x, y});
        }

        //检测是否有负环
        bool has = false;
        for(int i = 0; i < n; i++) {
            if(gragh[i][i] < 0) {
                has = true;
                break;
            }
        }
        if(has) {
            cout << "negative circle" << '\n';
            continue;
        }

        for(int i = 0; i < m; i++) {
            auto [x, y] = check[i];
            if(gragh[x][y] == INT_MAX) {
                cout << "none" << '\n';
            }
            else {
                cout << gragh[x][y] << '\n';
            }
        }
    }
    return 0;
}