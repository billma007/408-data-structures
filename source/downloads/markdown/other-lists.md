# 03 双链表循环链表与静态链表

## [用户材料] 本章课件与代码来源

《2.3.3_双链表.pdf》，PDF 第 5、7-8 页。

《2.3.4_循环链表.pdf》，PDF 第 4、8-10 页。

《2.3.5_静态链表.pdf》，PDF 第 4、7-8 页。

## 模型讲解

### 1. 双链表：多维护一条往前的连接

`prior` 保存前驱地址，`next` 保存后继地址。普通带头双链表的头结点 prior 为空，尾结点 next 为空。下面先按课件讲插入，再讲删除，最后推广循环形式。

在 p 后插入已申请的新结点 s，原后继记作 q：

```text
原来：p ⇄ q
目标：p ⇄ s ⇄ q
```

1. `s->next=p->next`：s 先记住 q。
2. 若 q 存在，`q->prior=s`：修复右侧返回连接。
3. `s->prior=p`：修复 s 的左侧连接。
4. `p->next=s`：最后把 p 接到 s。

为什么第二步要判空？当 p 本来是尾结点，没有 q，`p->next->prior` 会非法访问。四条连接可以按依赖关系调整部分顺序，但不能先丢掉旧后继。

### 2. 双链表删除与遍历

删除 p 的后继 q：先检查 p 和 q → `p->next=q->next` → 若 q 的后继存在，把其 prior 改为 p → 释放 q。课件用这套逻辑循环删除头结点之后的结点，最后再释放头结点。

遍历时向后写 `p=p->next`，向前写 `p=p->prior`；普通表以空指针结束。若调用“删除后继”，不要误把参数 p 当成被删除的 q。

### 3. 循环单链表：结束标志改了

课件初始化 `L->next=L`；非空时最后结点指回 L。链的逻辑顺序如下：

```text
L:[头] → [10] → [20] ┐
  ↑_________________|
```

空表：`L->next==L`。尾结点：`p->next==L`。遍历从 `p=L->next` 开始，循环条件改为 `p!=L`；不能再等到 `p==nullptr`，否则会无限转圈。

插入仍是单链表两次接线。删除后继前要确认 `p->next != L`，因为头结点不属于可删数据。保留尾指针可在 O(1) 找到它的后继即头结点；仅有头指针找尾仍要走一遍。

### 4. 循环双链表：空表也形成闭环

初始化 `L->next=L; L->prior=L;`。任何数据结点的前后都有结点，因此插入和删除的数据连接无需为“空后继”另写分支，但仍必须阻止把头结点当成普通元素删除。

补充推演：空表插 s 时，旧后继就是 L；执行普通双链后插的四步后得到 `L.next=s,L.prior=s,s.prior=L,s.next=L`。删除 s 又恢复 L 两个方向指向自己。

完整代码复用普通双链接线函数，并用 `DoubleCircleDelete` 保护头结点。**销毁循环表不能调用普通表的“直到 nullptr”销毁函数**，先删完数据结点，再释放头结点。

### 5. 静态链表：用数组下标代替地址

课件先定义 `data+next`，再约定数组第 0 格是头结点、`-1` 是链尾、其他空闲格的 next 可设为 `-2`。这些是当前讲义实现约定，不是所有静态链表都必须如此。

```text
物理下标：  0       1       2       3
内容：    [头,3]  [20,-1] [闲,-2] [10,1]
逻辑链：  0 → 3 → 1 → -1       即 10→20
```

补充完整实现按讲义的空闲标记做：

1. 初始化：头格 next=-1，其余 next=-2。
2. 查第 i-1 个前驱：从下标 p=0 开始，反复 `p=a[p].next`。
3. 插入：扫描一个 next=-2 的空格 s；填 data；`a[s].next=a[p].next; a[p].next=s`。
4. 删除：q 为前驱保存的后继下标；前驱跳过 q；q.next=-2，允许以后重新分配。

这是把指针链表的箭头改成整数索引；逻辑顺序不会因为存放在数组里就自动等于下标顺序。容量 10 中头格占一个位置，最多 9 个数据结点。

### 6. 复杂度与最早易错点

普通/循环双链在已知操作位置时接线 O(1)；找位序 O(n)。本例静态链表还要线性扫描空闲格，插入最坏 O(MaxSize+n)，不能笼统声称分配 O(1)。可另用空闲链改进，但这里沿用课件标记法。

复写时分别检查：普通表尾插是否判空、循环表是否用头结点作终止、静态表是否把“空闲 -2”和“链尾 -1”区分。不要把一个结构的结束标志套给另一个。

## 完整代码与运行入口

独立源码：[03_other_lists.cpp](../code/03_other_lists.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <cstdlib>
#include <iostream>
typedef struct DNode {
    int data;
    struct DNode *prior, *next;
} DNode, *DLinklist;

bool InitDLinkList(DLinklist &L) {
    L = (DNode *)std::malloc(sizeof(DNode));
    if (!L) return false;
    L->prior = L->next = nullptr;
    return true;
}
bool InsertNextDNode(DNode *p, DNode *s) {
    // s 为尚未入链的新结点。
    if (!p || !s || p == s) return false;
    s->next = p->next;
    if (p->next) p->next->prior = s;
    s->prior = p;
    p->next = s;
    return true;
}
bool DeleteNextDNode(DNode *p) {
    if (!p || !p->next) return false;
    DNode *q = p->next;
    p->next = q->next;
    if (q->next) q->next->prior = p;
    std::free(q);
    return true;
}
void DestroyDList(DLinklist &L) {
    while (L) { DNode *p = L; L = L->next; std::free(p); }
}

struct CNode { int data; CNode *next; };
bool InitCircle(CNode *&L) {
    L = (CNode *)std::malloc(sizeof(CNode));
    if (!L) return false;
    L->next = L;
    return true;
}
bool CircleInsert(CNode *p, int e) {
    CNode *s = (CNode *)std::malloc(sizeof(CNode));
    if (!s) return false;
    s->data = e;
    s->next = p->next;
    p->next = s;
    return true;
}
bool CircleDelete(CNode *L, CNode *p) {
    if (p->next == L) return false; // 不删除头结点。
    CNode *q = p->next;
    p->next = q->next;
    std::free(q);
    return true;
}
void DestroyCircle(CNode *&L) {
    while (L->next != L) CircleDelete(L, L);
    std::free(L);
    L = nullptr;
}
bool InitDoubleCircle(DLinklist &L) {
    if (!InitDLinkList(L)) return false;
    L->next = L->prior = L;
    return true;
}
bool DoubleCircleDelete(DNode *L, DNode *p) {
    if (p->next == L) return false;
    return DeleteNextDNode(p);
}
void DestroyDoubleCircle(DLinklist &L) {
    while (L->next != L) DoubleCircleDelete(L, L);
    std::free(L);
    L = nullptr;
}

const int MaxSize = 10;
typedef struct { int data; int next; } SLinkList[MaxSize];
void InitStatic(SLinkList a) {
    a[0].next = -1;
    for (int i = 1; i < MaxSize; ++i) a[i].next = -2;
}
bool StaticInsert(SLinkList a, int i, int e) {
    if (i < 1) return false;
    int p = 0;
    for (int j = 0; j < i - 1; ++j) {
        p = a[p].next;
        if (p == -1) return false;
    }
    int s = 1;
    while (s < MaxSize && a[s].next != -2) ++s;
    if (s == MaxSize) return false;
    a[s].data = e;
    a[s].next = a[p].next;
    a[p].next = s;
    return true;
}
bool StaticDelete(SLinkList a, int i, int &e) {
    if (i < 1) return false;
    int p = 0;
    for (int j = 0; j < i - 1; ++j) {
        p = a[p].next;
        if (p == -1) return false;
    }
    int q = a[p].next;
    if (q == -1) return false;
    e = a[q].data;
    a[p].next = a[q].next;
    a[q].next = -2;
    return true;
}
int main() {
    DLinklist L;
    assert(InitDLinkList(L));
    DNode *s = (DNode *)std::malloc(sizeof(DNode));
    assert(s); s->data = 3;
    assert(InsertNextDNode(L, s) && s->prior == L);
    assert(DeleteNextDNode(L) && L->next == nullptr);
    DestroyDList(L);
    CNode *C;
    assert(InitCircle(C) && C->next == C);
    assert(CircleInsert(C, 1) && CircleDelete(C, C));
    assert(!CircleDelete(C, C)); DestroyCircle(C);
    assert(InitDoubleCircle(L));
    s = (DNode *)std::malloc(sizeof(DNode)); assert(s); s->data = 9;
    assert(InsertNextDNode(L, s) && L->prior == s);
    assert(DoubleCircleDelete(L, L) && L->prior == L);
    DestroyDoubleCircle(L);
    SLinkList a; InitStatic(a);
    assert(StaticInsert(a, 1, 8) && StaticInsert(a, 1, 7));
    int e; assert(StaticDelete(a, 2, e) && e == 8);
    assert(StaticInsert(a, 2, 9)); // 重用释放的槽位。
    std::cout << "other lists: OK\n";
}
```
