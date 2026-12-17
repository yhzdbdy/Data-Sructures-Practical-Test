#include<bits/stdc++.h>
using namespace std;

const int maxIndex = 1e5 + 10;
class Stack{
    public:
    void push(int v) {
        st[++top] = v;
    }
    int pop() {
        if(top == -1) {cout << "invalid" << '\n'; return -1;}
        else {
            int k = st[top];
            top--;
            return k;
        }
    }
    private:
    //栈顶指针初始化为-1
    int top = -1;
    int st[maxIndex];
};
int main() {
    int n; cin >> n;
    Stack st;
    for(int i = 0; i < n; i++) {
        int sign; cin >> sign;
        if(sign == 1) {
            int val;
            cin >> val;
            st.push(val);
        }
        else {
            int v = st.pop();
            if(v != -1) {
                cout << v << '\n';
            }
        }
    }
    return 0;
}