#include<bits/stdc++.h>
using namespace std;
//判断是否合规
bool isValid(stack<char>& st, char op) {
    int fir[200];
    fir['<'] = 1;
    fir['('] = 2;
    fir['['] = 3;
    fir['{'] = 4;
    //当前优先级不能小于等于栈顶优先级
    if(st.empty() || fir[st.top()] > fir[op]) return true;
    return false;
}
int main() {
    int n; cin >> n;
    string s;
    
    while(cin >> s) {
        stack<char> st;
        int len = s.size();
        int i;
        for(i = 0; i < len; i++) {
            if(s[i] == '(' || s[i] == '<' || s[i] == '[' || s[i] == '{') {
                if(isValid(st, s[i])) {
                    st.push(s[i]);
                }
                else {
                    cout << "Fail" << '\n';
                    break;
                }
            }
            else if(s[i] == ')' || s[i] == '>' || s[i] == '}' || s[i] == ']') {


                

                //这里，，要记得加上，不然一开始就是右括号栈为空越界了 ！！！！
                if(st.empty()) {cout << "Fail" << '\n'; break;}





                if(s[i] == '>') {
                    if(st.top() != '<') {cout << "Fail" << '\n'; break;}
                }
                else if(s[i] == ')') {
                    if(st.top() != '(') {cout << "Fail" << '\n'; break;}
                }
                else if(s[i] == ']') {
                    if(st.top() != '[') {cout << "Fail" << '\n'; break;}
                }
                else if(s[i] == '}') {
                    if(st.top() != '{') {cout << "Fail" << '\n'; break;}
                }
                st.pop();
            }
        }

        //站还有元素
        if(i == len) {
            if(!st.empty()) {
            cout << "Fail" << '\n';
        }
        else
            cout << "Match" << '\n';
        }

    }
    return 0;
}