#include<bits/stdc++.h>
using namespace std;
int partition(vector<int>& R, int m, int n, int len) {
    int l = m + 1; int g = n;
    int k = R[m];
    //左边放小的元素，右边放大的元素
    while(l <= g) {
        while(l <= n && R[l] <= k) l++;
        while(R[g] > k) g--;
        if(l < g) {swap(R[l], R[g]); l++; g--;}
    }
    //最后交换第一个元素和g
    swap(R[m], R[g]);

    //打印
    for(int i = 1; i <= len; i++) {
        cout << R[i] << " ";
    }
    cout << '\n';

    return g;
}
void quickSort(vector<int>& R, int m, int n, int len) {
    if(m < n) {
        int k = partition(R, m, n, len);
        quickSort(R, m, k - 1, len);
        quickSort(R, k + 1, n, len);
    }
}
int main() {
    //输入时间优化
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);

    int n; cin >> n;
    //多建一位，让数组从1下标开始
    vector<int> R(n + 1);
    for(int i = 1; i <= n; i++) {
        cin >> R[i];
    }

    quickSort(R, 1, n, n);
    for(int i = 1; i <= n; i++) {
        cout << R[i] << " ";
    }
}