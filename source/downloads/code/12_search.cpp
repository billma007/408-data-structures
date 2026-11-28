#include <cassert>
#include <iostream>
using ElemType = int;
struct SSTable { ElemType *elem; int TableLen; };
int Search_Seq(SSTable ST, ElemType key) {
    int i;
    for (i = 0; i < ST.TableLen && ST.elem[i] != key; ++i) {}
    return i == ST.TableLen ? -1 : i;
}
int Search_Seq_Sentinel(SSTable ST, ElemType key) {
    // 本接口中 elem[1..TableLen] 才是实际数据。
    ST.elem[0] = key;
    int i;
    for (i = ST.TableLen; ST.elem[i] != key; --i) {}
    return i;
}
int Binary_Search(SSTable L, ElemType key) {
    int low = 0, high = L.TableLen - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (L.elem[mid] == key) return mid;
        else if (L.elem[mid] > key) high = mid - 1;
        else low = mid + 1;
    }
    return -1;
}
struct Index { ElemType maxValue; int low, high; };
int Block_Search(const int List[], const Index index[], int blocks, int key) {
    // 补充：找首个 maxValue >= key 的块，再块内顺序查找。
    int low = 0, high = blocks - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (index[mid].maxValue >= key) high = mid - 1;
        else low = mid + 1;
    }
    if (low == blocks) return -1;
    for (int j = index[low].low; j <= index[low].high; ++j)
        if (List[j] == key) return j;
    return -1;
}
int main() {
    int a[] = {7, 10, 13, 16, 19}; SSTable T{a, 5};
    assert(Search_Seq(T, 13) == 2 && Binary_Search(T, 19) == 4);
    assert(Binary_Search(T, 7) == 0 && Binary_Search(T, 12) == -1);
    SSTable E{nullptr, 0}; assert(Binary_Search(E, 1) == -1);
    int b[] = {0, 8, 3, 9};
    assert(Search_Seq_Sentinel({b, 3}, 3) == 2);
    assert(Search_Seq_Sentinel({b, 3}, 4) == 0);
    int c[] = {7, 10, 19, 13, 20, 16, 27, 22, 30};
    Index idx[] = {{10, 0, 1}, {20, 2, 5}, {30, 6, 8}};
    assert(Block_Search(c, idx, 3, 22) == 7);
    assert(Block_Search(c, idx, 3, 18) == -1 && Block_Search(c, idx, 3, 31) == -1);
    std::cout << "search: OK\n";
}
