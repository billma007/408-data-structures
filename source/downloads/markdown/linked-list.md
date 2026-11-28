# 02 单链表

## [用户材料] 本章课件与代码来源

《2.3.1_单链表的定义.pdf》，PDF 第 5、7 页。

《2.3.2_1_单链表的插入删除.pdf》，PDF 第 9、12、15、18、20、22 页。

《2.3.2_2_单链表的查找.pdf》，PDF 第 3、9 页。

《2.3.2_3_单链表的建立.pdf》，PDF 第 3、6、8 页。

## 模型讲解

### 1. 先把三个对象分清

`LNode` 是一个结点，包含 `data` 和 `next`；`LinkList` 是 `LNode*` 的别名；变量 L 是入口地址。带头链表有一个不存有效元素的头结点，编号为 0，`L->next` 才是第 1 个数据结点。

```text
L → [头|next] → [10|next] → [20|nullptr]
       编号0       位序1          位序2
```

不带头链表中 `L` 直接指第 1 个数据结点。这里两套代码分别命名，不能把一种初始化与另一种插删混用。

### 2. 初始化与查找：先会走，再会改

初始化申请头结点，判断申请是否成功，把 `L->next` 设为空。空表不是 L 为空，而是 L 后面没有数据结点。

`GetElem(L,i)` 的写法按“当前位置 p、当前编号 j”推出来：从 `p=L,j=0` 开始；只要 p 非空且 `j<i`，就走到 `p->next` 并把 j 加一。结束时 p 可能是第 i 个结点，也可能为空。i=0 返回头结点，这是实现插删很有用的约定。

`LocateElem(L,e)` 从 `L->next` 开始，只在 p 非空且数据不等于 e 时继续走；返回地址。`Length` 同样走一遍，但每遇一个数据结点就计数。三者都不是数组的 O(1) 跳转，最坏 O(n)。

### 3. 在 p 后插入：两条指针赋值顺序从图推

先申请 s 并写入 e。接线顺序如下，图中的横向顺序表示链的逻辑顺序，不是内存地址顺序。

```text
原来：p → q → ...
第一步：s->next = p->next     s → q
第二步：p->next = s          p → s → q
```

先保存旧后继，才可以覆盖 p 的后继。反过来会得到 `s->next=s`，q 后面的链也失去入口。这就是 `InsertNextNode` 的两行核心；p 为空必须拒绝。

按位序插入第 i 个：先用 `GetElem(L,i-1)` 找前驱，再调用后插。第 1 位的前驱正好是头结点，所以带头写法不需要额外处理第 1 位。合法插入范围最终由“前驱是否能找到”判断，尾部也能插。

### 4. 不带头时，第 1 位为什么单独写

没有“第 0 个头结点”，第 1 位插入要 `s->next=L; L=s;`。这改变入口 L，所以参数必须让调用者看到变化。i>1 时，从第 1 个结点开始找 i-1，再做后插。

删除第 1 位也类似：保存旧入口 q → 用 L 指向下一结点 → 取走 q 的内容 → 释放 q。完整代码中的 `InsertNoHead/DeleteNoHead` 是分开命名的补充接口。

### 5. 在给定 p 前插入：讲义的数据交换法

如果只给 p，不给前驱，就不能直接改“前驱的 next”。讲义的办法：把新结点 s 接到 p 后面，再交换 p 与 s 的数据。逻辑序列上新数据就在旧数据前面了。

```text
原来：p:[10] → [20]
后插：p:[10] → s:[7] → [20]
交换：p:[7]  → s:[10] → [20]
```

这保持的是**数据顺序**，没有保持“原来 10 一直住在 p 地址”这个身份。若其他地方把地址当成固定对象身份，就不能直接套此技巧。传入的 s 必须是尚未入链的新结点，不能把链上已有结点再接进来。

### 6. 按位序删除：要改的是前驱的连接

1. 找第 i-1 个结点 p；p 不存在则失败。
2. 检查 `p->next`，不存在表示没有第 i 个元素。
3. 令 `q=p->next`，保存 `e=q->data`。
4. `p->next=q->next` 让链跳过 q。
5. `free(q)`，之后不再读取 q。

```text
删除前：p → q → r
删除后：p ───→ r     q 的空间释放
```

只给 p 的 `DeleteNode(p)` 又是覆盖技巧：复制后继数据进 p，再删除后继。**p 是尾结点时不能这么删**。讲义第 22 页只检查了 p，补全程序还检查 `p->next`，防止对空后继解引用。它同样不保持结点身份。

### 7. 尾插建表与头插建表，逐轮追入口

讲义用输入值 9999 表示结束；9999 不入表。完整程序把 `scanf` 换为 `std::cin`，并补了输入结束处理，算法步骤不变。这两个建表函数用于**创建新表**，不要直接覆盖一个尚未销毁的旧表。

尾插：初始化头结点 → `r=L` → 每次把 x 接在 r 后面 → `r=r->next`。r 始终是当前尾结点；这让每次插入 O(1)，建 n 个结点总 O(n)。

头插：每次都插在 L 后面。补充输入 `10 16 27 9999` 的结果：

| 已处理输入 | 尾插得到的数据顺序 | 头插得到的数据顺序 |
| --- | --- | --- |
| 10 | 10 | 10 |
| 16 | 10→16 | 16→10 |
| 27 | 10→16→27 | 27→16→10 |

头插不是把 L 改成新数据结点，带头模式中 L 一直指向头结点。它与逆置相通，但“新建逆序表”和“在原结点上原地逆置”不是同一个接口。

### 8. 从零复写顺序与检查

先定义结点 → 初始化 → 按位查找 → 后插 → 按位插 → 按位删 → 两种建表；再理解前插/指定结点删除的技巧。销毁时每次先保存下一入口，再释放当前结点；不得释放后再读 `p->next`。

已知前驱的接线 O(1)；按位序插删需要找前驱，最坏 O(n)。空链、仅一个元素、插删第一个和最后一个、越界、指定尾结点删除，都要检查。

## 完整代码与运行入口

独立源码：[02_linked_list.cpp](../code/02_linked_list.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <cstdlib>
#include <iostream>
using ElemType = int;
typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

bool InitList(LinkList &L) {
    L = (LNode *)std::malloc(sizeof(LNode));
    if (!L) return false;
    L->next = nullptr;
    return true;
}

LNode *GetElem(LinkList L, int i) {
    if (i < 0) return nullptr;
    LNode *p = L;
    int j = 0; // 头结点编号 0。
    while (p != nullptr && j < i) {
        p = p->next;
        ++j;
    }
    return p;
}

LNode *LocateElem(LinkList L, ElemType e) {
    LNode *p = L->next;
    while (p != nullptr && p->data != e) p = p->next;
    return p;
}

int Length(LinkList L) {
    int len = 0;
    for (LNode *p = L->next; p != nullptr; p = p->next) ++len;
    return len;
}

bool InsertNextNode(LNode *p, ElemType e) {
    if (!p) return false;
    LNode *s = (LNode *)std::malloc(sizeof(LNode));
    if (!s) return false;
    s->data = e;
    s->next = p->next;
    p->next = s;
    return true;
}

bool ListInsert(LinkList &L, int i, ElemType e) {
    if (i < 1) return false;
    LNode *p = GetElem(L, i - 1);
    return InsertNextNode(p, e);
}

bool InsertPriorNode(LNode *p, LNode *s) {
    // s 是新申请且尚未入链的结点；p 必须是数据结点。
    if (!p || !s || p == s) return false;
    s->next = p->next;
    p->next = s;
    ElemType temp = p->data;
    p->data = s->data;
    s->data = temp;
    return true;
}

bool ListDelete(LinkList &L, int i, ElemType &e) {
    if (i < 1) return false;
    LNode *p = GetElem(L, i - 1);
    if (!p || !p->next) return false;
    LNode *q = p->next;
    e = q->data;
    p->next = q->next;
    std::free(q);
    return true;
}

bool DeleteNode(LNode *p) {
    // 数据覆盖法：不能处理尾结点，也不保持结点身份。
    if (!p || !p->next) return false;
    LNode *q = p->next;
    p->data = q->data;
    p->next = q->next;
    std::free(q);
    return true;
}

LinkList List_TailInsert(LinkList &L) {
    if (!InitList(L)) return nullptr;
    LNode *r = L;
    int x;
    while (std::cin >> x && x != 9999) {
        if (!InsertNextNode(r, x)) return L;
        r = r->next;
    }
    return L;
}

LinkList List_HeadInsert(LinkList &L) {
    if (!InitList(L)) return nullptr;
    int x;
    while (std::cin >> x && x != 9999)
        if (!InsertNextNode(L, x)) break;
    return L;
}

bool InsertNoHead(LinkList &L, int i, ElemType e) {
    if (i < 1) return false;
    if (i == 1) {
        LNode *s = (LNode *)std::malloc(sizeof(LNode));
        if (!s) return false;
        s->data = e;
        s->next = L;
        L = s;
        return true;
    }
    LNode *p = L;
    int j = 1;
    while (p && j < i - 1) { p = p->next; ++j; }
    return InsertNextNode(p, e);
}

bool DeleteNoHead(LinkList &L, int i, ElemType &e) {
    if (i < 1 || !L) return false;
    if (i == 1) {
        LNode *q = L;
        e = q->data;
        L = q->next;
        std::free(q);
        return true;
    }
    LNode *p = L;
    for (int j = 1; p && j < i - 1; ++j) p = p->next;
    if (!p || !p->next) return false;
    LNode *q = p->next;
    e = q->data;
    p->next = q->next;
    std::free(q);
    return true;
}

void DestroyList(LinkList &L) {
    // 带头/不带头的非循环链表均可：把所有结点释放。
    while (L) { LNode *p = L; L = L->next; std::free(p); }
}

int main() {
    LinkList L;
    assert(InitList(L));
    assert(ListInsert(L, 1, 10) && ListInsert(L, 2, 30));
    assert(ListInsert(L, 2, 20));
    assert(Length(L) == 3 && LocateElem(L, 20) == GetElem(L, 2));
    assert(GetElem(L, 0) == L && !GetElem(L, 4));
    int e;
    assert(ListDelete(L, 3, e) && e == 30);
    assert(!DeleteNode(GetElem(L, 2)));
    assert(DeleteNode(GetElem(L, 1)) && GetElem(L, 1)->data == 20);
    DestroyList(L);
    LinkList H = nullptr;
    assert(InsertNoHead(H, 1, 7) && InsertNoHead(H, 1, 6));
    assert(DeleteNoHead(H, 1, e) && e == 6);
    DestroyList(H);
    std::cout << "linked list: OK\n";
}
```
