#include<bits/stdc++.h>
using namespace std;
void shiftDown(vector<int>& R, int n, int i) {
    //最多搜索到最后一个非叶子节点
    while(i <= n / 2) {
        //默认两个孩子最大的是左孩子
        int maxIndex = i * 2;
        //右孩子更大
        if((maxIndex + 1 <= n) && (R[maxIndex] < R[maxIndex + 1])) {
            maxIndex++;
        }

        if(R[i] >= R[maxIndex]) {
            return;
        }

        //否则下沉
        swap(R[i], R[maxIndex]);
        i = maxIndex;
    }
}
void buildHeap(vector<int>& R, int n) {
    //从下往上建堆
    for(int i = n / 2; i >= 1; i--) {
        shiftDown(R, n, i);
    }

    for(int i = 1; i <= n; i++) {
        cout << R[i] << " ";
    }
    cout << '\n';
}

void HeapSort(vector<int>& R, int n) {
    //由于每次堆顶都是最大元素，直接和最后一个元素交换位置、
    buildHeap(R, n);
    for(int i = n; i > 1; i--) {
        swap(R[i], R[1]);
        //第一个元素下沉,已经动好的元素不要管
        shiftDown(R, i - 1, 1);

        for(int j = 1; j <= n; j++) {
            cout << R[j] << " ";
        }
        cout << '\n';
    }
}

int main() {
    int n; cin >> n;
    vector<int> R(n + 1);
    for(int i = 1; i <= n; i++) {
        cin >> R[i];
    }

    HeapSort(R, n);
    return 0;
}