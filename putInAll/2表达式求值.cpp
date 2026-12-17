#include<bits/stdc++.h>
using namespace std;
int getPriority(char op) {
    if(op == '+' || op == '-') return 1;
    if(op == '*' || op == '/') return 2;
    return 3;
}
int quickPow(int a, int b) {
    if(b == 0 || a == 1) return 1; 
    int sum = quickPow(a, b / 2);
    if(b % 2 == 1) return sum * sum * a;
    return sum * sum;
}
int getRes(char op, int a, int b, bool& safe) {
    if(op == '+') return a + b;
    else if(op == '-') return b - a;
    else if(op == '*') return a * b;
    else if(op == '/') {
        if(a == 0) {safe = false; return -1;}
        return b / a;
    }
    else {
        return quickPow(b, a);
    }
}

int caculate(string& s, bool& safe) {
    stack<int> num;
    stack<char> oper;

    for(int i = 0; i < s.size(); i++) {


        //一定要先写这个是数字再开始判断啊 ！！！ 不然每次都会加sum，而sum初始化为了一个0
        if(s[i] <= '9' && s[i] >= '0') {
            int sum = 0;
            while(s[i] <= '9' && s[i] >= '0') {
                sum *= 10;
                sum += s[i] - '0';
                i++;
            }
            num.push(sum);
            if(i >= s.size()) break;
        }


        //左括号直接压栈
        if(s[i] == '(') oper.push(s[i]);
        //右括号弹栈直到碰到左括号
        else if(s[i] == ')') {
            while(safe && oper.top() != '(') {
                char op = oper.top(); oper.pop();
                int a = num.top(); num.pop();
                int b = num.top(); num.pop();
                
                int k = getRes(op, a, b, safe);
                num.push(k);
            }
            oper.pop();
            if(!safe) {cout << "INVALID" << '\n'; break;}
        }

        else {
            //当前优先级小于等于栈顶，弹栈
            while(safe && !oper.empty() && oper.top() != '(' && getPriority(s[i]) <= getPriority(oper.top())) {
                char op = oper.top(); oper.pop();
                int a = num.top(); num.pop();
                int b = num.top(); num.pop();
                
                int k = getRes(op, a, b, safe);
                num.push(k);
            }
            if(!safe) {cout << "INVALID" << '\n'; break;}
            oper.push(s[i]);
        }
    }

    if(safe)
    {        
        while(safe && !oper.empty()) {
          char op = oper.top(); oper.pop();
          int a = num.top(); num.pop();
         int b = num.top(); num.pop();
                
          int k = getRes(op, a, b, safe);
         num.push(k);
        }
        if(!safe) {cout << "INVALID" << '\n';}
    }
    
    return num.top();
}
int main() {
    string s;
    while(cin >> s) {
        //标记是否出现除数为0
        bool safe = true;
        int k = caculate(s, safe);
        if(safe) cout << k << '\n';
    }

    return 0;
}