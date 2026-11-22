#include<bits/stdc++.h>
using namespace std;
/*
先构建哈夫曼树，再对每个字符进行编码，最后进行解码
*/
class HaffmanTree{
public:
    char c;
    int weight;
    char minNode;
    HaffmanTree* left;
    HaffmanTree* right;
    HaffmanTree(char c, int w, int node) : c(c), weight(w), minNode(node){
        left = nullptr;
        right = nullptr;
    }
};
struct cmp {
    //实现最小堆比较函数
    bool operator() (HaffmanTree* a, HaffmanTree* b) {
        //相等时判断，不等时判断minNode，一定要在优先队列就直接实现这个逻辑
        if(a -> weight != b -> weight)
            return a -> weight > b -> weight;
        return a -> minNode > b -> minNode;
    }
};
HaffmanTree* findMin(HaffmanTree* a, HaffmanTree* b) {
    if(a -> minNode < b -> minNode) return a;
    return b;
}
HaffmanTree* buildTree(vector<HaffmanTree*>& node, int& wpl) {
    int n = node.size();
    if(n == 0) return nullptr;
    priority_queue<HaffmanTree*, vector<HaffmanTree*>, cmp> myQue;
    //入队
    for(int i = 0; i < n; i++) {
        myQue.push(node[i]);
    }
    //建树
    while(myQue.size() > 1) {
        HaffmanTree* leftTree = myQue.top();
        myQue.pop();
        HaffmanTree* rightTree = myQue.top();
        myQue.pop();
        //找到左右子树最小字符赋给父节点
        HaffmanTree* min = findMin(leftTree, rightTree);
        HaffmanTree* cur = new HaffmanTree('a', leftTree -> weight + rightTree -> weight, min -> minNode);
        // if(leftTree -> weight > rightTree -> weight) {
        //     cur -> left = rightTree;
        //     cur -> right = leftTree;
        // } 
        cur -> left = leftTree;
        cur -> right = rightTree;

        // else{
        //     //相等选最小的字符在左边
        //     if(leftTree -> minNode > rightTree -> minNode) {
        //         cur -> left = rightTree;
        //         cur -> right = leftTree;
        //     } 
        //     else if(leftTree -> minNode < rightTree -> minNode) {
        //         cur -> left = leftTree;
        //         cur -> right = rightTree;
        //     }
        // }
        wpl += (leftTree -> weight + rightTree -> weight);
        myQue.push(cur);
    }
    // cout << wpl << '\n';
    return myQue.top();
}
//编码,由于沿着根向下左0右1，使用先根遍历
void genCode(HaffmanTree* root, string code[], string curcode) {
    //终止条件
    if(root -> left == nullptr && root -> right == nullptr) {
        code[root -> c] = curcode;
        return;
    }
    genCode(root -> left, code, curcode + '0');
    genCode(root -> right, code, curcode + '1');
}

//解码
string deCode(string& codes, HaffmanTree* root) {
    string ans = "";
    HaffmanTree* p = root;
    //遍历codes
    for(char c : codes) {
        //终止条件，到达叶子节点,不能写在这里，不然最后一个字符没了
        // if(p -> left == nullptr, p -> right == nullptr) {
        //     ans += p -> c;
        //     //p回归
        //     p = root;
        // }
        //左0右1
        if(c == '0') {
            p = p -> left;
        }
        else {
            p = p -> right;
        }
        if(p -> left == nullptr, p -> right == nullptr) {
            ans += p -> c;
            //p回归
            p = root;
        }
    }
    return ans;
}

int main() {
    int n; cin >> n;
    char c; int weight; 
    vector<HaffmanTree*> node(n);
    for(int i = 0; i < n; i++) {
        cin >> c; cin >> weight;
        //初始化最小是自己
        HaffmanTree* root = new HaffmanTree(c, weight, c);
        node[i] = root;
    }
    //建树
    int wpl = 0;
    HaffmanTree* root = buildTree(node, wpl);
    //记录每个字符的编码
    string code[200];
    genCode(root, code, "");
    // for(int i = 0; i < n; i++) {
    //     cout << node[i] -> c << " " << code[node[i] -> c] << '\n';
    // }
    //解码
    string codes; cin >> codes;
    cout << wpl << '\n';
    for(int i = 0; i < n; i++) {
        cout << node[i] -> c << ":" << code[node[i] -> c] << '\n';
    }
    cout << deCode(codes, root);
    return 0;
}