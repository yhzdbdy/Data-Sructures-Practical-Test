#include<bits/stdc++.h>
using namespace std;

const int maxIndex = 1e5 + 10;
class Queue{
    public:
    void push(int val) {
        que[Rear++] = val;
    }
    int pop() {
        if(Front == Rear) {cout << "invalid" << '\n'; return -1;}
        return que[Front++];
    }
    private:
    int Front = 0;
    int Rear = 0;
    int que[maxIndex];
};
int main() {
    int n; cin >> n;
    Queue que;
    for(int i = 0; i < n; i++) {
        int sign; cin >> sign;
        if(sign == 1 ) {
            int cal; cin >> cal;
            que.push(cal);
        }
        else {
            int k = que.pop();
            if(k != -1) {
                cout << k << '\n';
            }
        }
    }
    return 0;
}