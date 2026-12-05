#include<bits/stdc++.h>
using namespace std;
class node{
public:
    int val;
    node* left = nullptr;
    node* right = nullptr;
    node(int val) : val(val) {

    }
};
void buildTree(node*& root) {
    int n; cin >> n;
    if(n == 0) {
        root = nullptr;
        return;
    }
    root = new node(n);

    buildTree(root -> left);
    buildTree(root -> right);
}

int main() {
    node* root = nullptr;
    buildTree(root);

    //使用层序遍历
    deque<node*> que; que.push_back(root);
    //标记每层的第一个和最后一个节点，每层的节点个数
    int firstNode; int lastNode; int n;
    while(!que.empty()) {
        n = que.size();
        firstNode = que.front() -> val;
        lastNode = que.back() -> val;
        for(int i = 0; i < n; i++) {
            node* cur = que.front(); que.pop_front();
            if(cur -> left) {
                que.push_back(cur -> left);
            }
            if(cur -> right) {
                que.push_back(cur -> right);
            }
        }
    }
    //走出while代表上次处理的是最后一层
    if(n == 1) cout << 0;
    else {cout << abs(firstNode - lastNode);}
    return 0;
}
