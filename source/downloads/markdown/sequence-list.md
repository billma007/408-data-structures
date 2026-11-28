# 01 顺序表

## [用户材料] 本章课件与代码来源

《2.2.1_顺序表的定义.pdf》，PDF 第 4、8-10 页。

《2.2.2_1_顺序表的插入删除.pdf》，PDF 第 5、8 页。

《2.2.2_2_顺序表的查找.pdf》，PDF 第 3、11 页。

## 模型讲解

### 1. 先定义，再初始化

本章先学数组、结构体和引用。顺序表把元素连续存放；`data` 放内容，`length` 记录已使用的元素数。**容量**是最多能放几个，**长度**是现在放了几个。

讲义先讲静态分配 `SqList`，再讲动态分配 `SeqList`，最后说明随机访问、扩容和插删的代价；本章沿用这个顺序。静态表的初始化只要 `L.length=0`。不必把数组清零：`length` 之外的单元不是有效元素，但也不能把那些未初始化内容拿来读取。

### 2. 按位序插入 ListInsert：先腾地方

函数要完成：在第 i 个位置放 e，原来的第 i 个及以后元素后移，返回是否成功。

1. 写合法位序 `1 <= i <= length+1`。空表也可以插入第 1 个，尾插允许 `length+1`。
2. 写容量检查 `length < MaxSize`。否则没有腾挪后的落脚位置。
3. 从后向前移动。最后一个有效下标是 `length-1`，先复制到 `data[length]`，再继续前一个，避免覆盖尚未搬走的内容。
4. 将 `e` 写入 `data[i-1]`，长度加一，返回 true。

补充例子：`[10,20,30]`，在第 2 位插 15。图和表都按下标从小到大排列；`_` 表示尚未使用位置。

| 执行步骤 | data[0..3] | 为什么 |
| --- | --- | --- |
| 初态 length=3 | 10,20,30,_ | 有 3 个有效元素 |
| j=3：data[3]=data[2] | 10,20,30,30 | 先保住末尾 30 |
| j=2：data[2]=data[1] | 10,20,20,30 | 再搬走 20 |
| data[1]=15，length=4 | 10,15,20,30 | 空位填入新值 |

`j` 在这里是**目标下标**，从 `length` 到 `i`，所以循环写 `j>=i`。如果从前往后搬，第一个被覆盖的值会被重复复制到后面，原数据丢失。

### 3. 按位序删除 ListDelete：先保存，再填洞

1. 有效范围改为 `1 <= i <= length`。删除不能指向表尾后的空位置。
2. `e=data[i-1]`，先保存被删值。
3. 从前向后，把下标 i 到 `length-1` 的元素依次复制到前一格：`data[j-1]=data[j]`。
4. 长度减一。数组末尾可能残留旧值，但它已不属于有效表。

补充例子：从 `[10,15,20,30]` 删除第 2 位：先 `e=15`，再 `20→下标1`，再 `30→下标2`，最后长度从 4 变 3。若先减长度再照原循环搬，会少搬一个元素。

### 4. 两种查找不是同一个返回值

- `GetElem(L,i)`：已经知道位序，直接返回 `data[i-1]` 的内容；课件接口预设位序有效。程序用断言提醒这个前提。
- `LocateElem(L,e)`：知道内容 e，从头比较，遇到相等的 `data[i]` 就返回**位序 i+1**；找不到返回 0。

写按值查找时，循环下标 i 从 0 开始，到 `i<length` 停止。不能把返回的 i+1 当数组下标再次直接访问。

### 5. 动态表扩容 IncreaseSize：换房子，搬数据

动态表的 `data` 是地址变量，数组空间另行申请。讲义的过程是：保存旧地址 p → 申请更大的连续空间 → 复制有效元素 → 更新容量 → 释放旧空间。

```text
扩容前：L.data ──> [10][20][30]...[容量10]
扩容后：L.data ──> [10][20][30]........[容量15]
           p   ──> 旧空间，复制完成后释放
```

实现中先用 q 接新地址，成功后才改 `L.data`；这项补充保证申请失败时旧数据仍可使用。`length` 不变，因为扩容没有新增逻辑元素。`IncreaseSize(D,5)` 是增加 5 个位置，不是把总容量设为 5。

### 6. 自己复写时的检查与复杂度

先写定义和初始化；只实现尾插跑通，再推广任意位序；接着实现删除、查找，最后扩容。插删最坏 O(n)，直接取元素 O(1)，按值查找 O(n)，扩容复制有效元素 O(n)。这些循环只用常数个辅助变量；扩容时额外申请的新数组为 O(n) 量级空间，不能把它算作 O(1)。

检查空表第 1 位插入、尾插、满表、删除首尾、非法位序、找不到元素。不要把第七章顺序查找的“下标/-1”返回约定移到这里。

## 完整代码与运行入口

独立源码：[01_sequence_list.cpp](../code/01_sequence_list.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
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
```
