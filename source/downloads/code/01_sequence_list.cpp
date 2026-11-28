#include <cassert>
#include <cstdlib>
#include <iostream>
using ElemType = int;
const int MaxSize = 10;
const int InitSize = 10;

typedef struct {
    ElemType data[MaxSize];
    int length;
} SqList;

void InitList(SqList &L) { L.length = 0; }

bool ListInsert(SqList &L, int i, ElemType e) {
    if (i < 1 || i > L.length + 1) return false;
    if (L.length >= MaxSize) return false;
    for (int j = L.length; j >= i; --j)
        L.data[j] = L.data[j - 1];
    L.data[i - 1] = e;
    ++L.length;
    return true;
}

bool ListDelete(SqList &L, int i, ElemType &e) {
    if (i < 1 || i > L.length) return false;
    e = L.data[i - 1];
    for (int j = i; j < L.length; ++j)
        L.data[j - 1] = L.data[j];
    --L.length;
    return true;
}

ElemType GetElem(SqList L, int i) {
    // 讲义接口：调用者保证 1 <= i <= length。
    assert(i >= 1 && i <= L.length);
    return L.data[i - 1];
}

int LocateElem(SqList L, ElemType e) {
    for (int i = 0; i < L.length; ++i)
        if (L.data[i] == e) return i + 1;
    return 0;
}

typedef struct {
    ElemType *data;
    int MaxSize;
    int length;
} SeqList;

bool InitList(SeqList &L) {
    L.data = (ElemType *)std::malloc(InitSize * sizeof(ElemType));
    L.length = 0;
    L.MaxSize = L.data ? InitSize : 0;
    return L.data != nullptr;
}

bool IncreaseSize(SeqList &L, int len) {
    if (len <= 0) return false;
    ElemType *p = L.data;
    ElemType *q = (ElemType *)std::malloc((L.MaxSize + len) * sizeof(ElemType));
    if (!q) return false; // 补充：失败时保留原表。
    for (int i = 0; i < L.length; ++i) q[i] = p[i];
    L.data = q;
    L.MaxSize += len;
    std::free(p);
    return true;
}

void DestroyList(SeqList &L) {
    std::free(L.data);
    L.data = nullptr;
    L.length = L.MaxSize = 0;
}

int main() {
    SqList L;
    InitList(L);
    assert(ListInsert(L, 1, 10));
    assert(ListInsert(L, 2, 30));
    assert(ListInsert(L, 2, 20));
    assert(GetElem(L, 2) == 20 && LocateElem(L, 30) == 3);
    int e;
    assert(!ListDelete(L, 0, e));
    assert(ListDelete(L, 2, e) && e == 20);
    assert(!ListInsert(L, 4, 99));
    for (int i = L.length; i < MaxSize; ++i) assert(ListInsert(L, L.length + 1, i));
    assert(!ListInsert(L, 1, 99));
    SeqList D;
    assert(InitList(D));
    D.data[0] = 42;
    D.length = 1;
    assert(IncreaseSize(D, 5) && D.MaxSize == 15 && D.data[0] == 42);
    DestroyList(D);
    std::cout << "sequence list: OK\n";
}
