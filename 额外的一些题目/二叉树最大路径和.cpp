#include<bits/stdc++.h>
using namespace std;
/*
取得最大的路径，同时要最短，最左上的路径
设置全局变量寻找最大同时最短的路径，
将同样长同样短的路径存入ans，最后取第一个子数组就行
*/
class TreeNode{
public:
    int val;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
    TreeNode(int val) : val(val) {

    }
};
//建树
void buildTree(TreeNode*& root) {
    int n; cin >> n;
    if(n == 0) {
        root = nullptr;
        return;
    }

    //创建本节点
    root = new TreeNode(n);

    buildTree(root -> left);
    buildTree(root -> right);
}
//最终答案
vector<int> ans;
//定义最大和
int maxSum = INT_MIN;
//定义佳起始位置
int bestStart = 0;

//需要对当前路径上的每个节点压入path，相当于每个路径操作一个数组
void preOrder(TreeNode* root, vector<int>& path, int sum, int start) {
    //终止条件
    if(root == nullptr) {
        return;
    }
    //当前总和小于等于0时重置sum和start
    if(sum <= 0) {
        sum = 0;
        //即下一个元素的下标
        start = path.size();
    }

    //处理当前节点
    path.push_back(root -> val);
    sum += root -> val;

    //当前路径长度
    int lenth = path.size() - start;
    //更新最佳区间：和更大或者区间更短
    if(sum > maxSum || (sum == maxSum && (lenth < ans.size() || (lenth == ans.size() && start < bestStart)))) {
        maxSum = sum;
        bestStart = start;
        ans.assign(path.begin() + start, path.end());
    }

    preOrder(root -> left, path, sum, start);
    preOrder(root -> right, path, sum, start);
    //叶子节点会弹出这个节点，保证每次操作的数组是同一个路径上的
    path.pop_back();
}
int main() {
    //建树
    TreeNode* root = nullptr;
    buildTree(root);


    vector<int> path;
    //先根遍历
    preOrder(root, path, 0, 0);

    cout << maxSum << '\n';
    for(int v : ans) {
        cout << v << " ";
    }
    return 0;
}