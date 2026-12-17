#include<bits/stdc++.h.>
using namespace std;
struct ListNode{
    int val;
    ListNode* next = nullptr;
    ListNode(int n) : val(n){

    }
};
int main() {
    int n; cin >> n;
    int val;
    //建一个哨兵节点
    ListNode* head = new ListNode(-1);
    ListNode* pre = head;
    for(int i = 0; i < n; i++) {
        cin >> val;
        ListNode* cur = new ListNode(val);
        pre -> next = cur;
        pre = cur;
    }
    int m; cin >> m;
    int sign;
    for(int i = 0; i < m; i++) {
        cin >> sign;
        pre = head;
        ListNode* cur = pre;
        //标记是否合规
        bool see = true;
        if(sign == 0) {
            int id; cin >> id;
            int data; cin >> data;
            if(id > n) see = false;
            //插入
            if(see) {            
                for(int j = 0; j < id; j++) {
                    cur = cur -> next;
                }
                ListNode* nextNode = cur -> next;
                ListNode* newNode = new ListNode(data);
                cur -> next = newNode;
                newNode -> next = nextNode;
                n++;
            }
        }
        else {
            int id; cin >> id;
            if(id == 0 || id > n) see = false;
            //删除
            if(see) {
                cur = cur -> next;
                for(int j = 1; j < id; j++) {
                    pre = cur;
                    cur = cur -> next;
                }
                pre -> next = cur -> next;
                n--;
            }
        }
    }

    pre = head;
    pre = pre -> next;
    while(pre) {
        cout << pre -> val << " ";
        pre = pre -> next;
    }
    return 0;
}