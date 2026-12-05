#include<bits/stdc++.h>
using namespace std;

/*
记录子数组的累加和使用前缀和数组,
哈希表标记每个和的下标
每次得到当前前缀和x，在哈希表寻找另一半k-x的下标
得到此次子数组
*/

class Node{
public:
    int val;
    Node* left = nullptr;
    Node* right = nullptr;
    Node(int val) : val(val) {

    }
};
void buildTree(Node*& root) {
    int n; cin >> n;
    if(n == 0) {
        root = nullptr;
        return;
    }
    root = new Node(n);
    buildTree(root -> left);
    buildTree(root -> right);
}
//返回的答案
vector<int> ans;
//前缀和数组,初始化第一个元素是0
vector<int> preSum(1, 0);
//presum， index
unordered_map<int, int> myMAp;
//最短长度
int bestLenth = INT_MAX;

void preOrder(Node* root, int k) {
    //终止条件
    if(root == nullptr) {
        return;
    }

    //当前前缀和数组的大小
    int n = preSum.size();
    int sum = preSum[n - 1] + root -> val;
    preSum.push_back(sum);

    //需要配对的前缀和
    int need = sum - k;
    if(myMAp.find(need) != myMAp.end()) {
        
    }
}
int main() {
    Node* root = nullptr;
    buildTree(root);
    int k; cin >> k;


}
