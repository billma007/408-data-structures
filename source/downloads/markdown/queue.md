# 05 队列

## [用户材料] 本章课件与代码来源

《3.2.2_队列的顺序实现.pdf》，PDF 第 3、7、9、11、13 页。

《3.2.3_队列的链式实现.pdf》，PDF 第 3、5-6、8-9 页。

## 模型讲解

### 1. 先分清队首、队尾位置

队列先进先出，队尾入、队首出。本章顺序队列遵循讲义：front 指向队首元素，rear 指向队尾元素的**下一个待写位置**。初始化两者均为 0。它们存的是下标，不是元素个数。

### 2. 循环队列为什么取模

普通数组走到末尾后，前面可能因出队留下空位。把“加一”改为 `(下标+1)%MaxSize`，即可从最后一格回到第 0 格。这只是逻辑上的环，数组仍然是一段连续空间。

本版本牺牲一个单元区分空与满：

| 问题 | 判断/公式 | 原因 |
| --- | --- | --- |
| 空 | front==rear | 队首追到下一待写位置 |
| 满 | (rear+1)%MaxSize==front | 再走一步就追上队首 |
| 长度 | (rear-front+MaxSize)%MaxSize | 跨过数组末端也能计数 |
| 容量 | MaxSize-1 | 保留一格分辨状态 |

### 3. 入队 EnQueue 和出队 DeQueue

入队：判满 → `data[rear]=x` → rear 循环后移。先写再移，因为 rear 本来已经指着该写的空格。

出队：判空 → `x=data[front]` → front 循环后移。GetHead 只读 front 位置，不移动指针。

补充例子使用容量数组长度 5，按队首到队尾列逻辑内容：

| 操作后的状态 | front | rear | 逻辑队列 |
| --- | --- | --- | --- |
| 初始 | 0 | 0 | 空 |
| 入 10,20,30,40 | 0 | 4 | 10→20→30→40，已满 |
| 出 10,20 | 2 | 4 | 30→40 |
| 入 50 | 2 | 0 | 30→40→50 |
| 入 60 | 2 | 1 | 30→40→50→60，已满 |

此时 rear < front 但队列并不空。直接用 `rear-front` 会得到负数，必须用循环长度公式。

### 4. 讲义中的 size/tag 方案怎样理解

如果另加 size，初始化为 0，成功入队 ++size、出队 --size，空为 0，满为 MaxSize，就能使用所有单元。tag 方案则在 front==rear 时用最后发生的是入队还是出队来区分。这是**另一整套状态约定**，不能只把主版本判满改成 `front==rear` 而不维护额外状态。

完整程序主接口采用牺牲一格；size/tag 只作讲义对照说明。它们都不改变先进先出这一逻辑规则。

### 5. 链队列：尾插头删

带头版本中 front 指头结点，rear 指实际最后结点；空队列时两个指针都指头结点。

```text
front → [头] → [10] → [20] ← rear
```

入队分四步：申请 s → 填 data 并令 s.next 为空 → `rear->next=s` → `rear=s`。这与循环队列 rear 的含义不同，链队列 rear 指现存尾结点，不指空位置。

出队：令 `p=front->next` → 保存数据 → 头结点跳过 p → 若 p 正好是 rear，令 `rear=front` → 释放 p。

最后一个元素出队后，如果不修复 rear，它将指向已释放空间；下一次 `rear->next=s` 会出错。因此“删空后再入一次”是必须检查的边界。

不带头版本初始化两者为空；第一次入队要同时设置 front/rear；最后一个出队后两者恢复空。完整程序用 NoHeadQueue 单独命名，避免误读。

### 6. 双端队列怎样由现有代码扩展

模型补充：沿用循环队列状态，队尾入队和队首出队已经有了；队首入队要先把 front 往前退一格，再写入；队尾出队先把 rear 往前退一格，再读取。向前退写 `(下标-1+MaxSize)%MaxSize`，避免负数取模。

四种基本操作都 O(1)。顺序队列空间固定为 O(MaxSize)，链队列有 n 个数据结点时占 O(n)。本章代码实际检查了跨末端入队、满/空、最后结点出队及再次入队。

## 完整代码与运行入口

独立源码：[05_queue.cpp](../code/05_queue.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <cstdlib>
#include <iostream>
using ElemType = int;
const int MaxSize = 10;
typedef struct { ElemType data[MaxSize]; int front, rear; } SqQueue;
void InitQueue(SqQueue &Q) { Q.front = Q.rear = 0; }
bool IsEmpty(SqQueue Q) { return Q.front == Q.rear; }
bool EnQueue(SqQueue &Q, ElemType x) {
    if ((Q.rear + 1) % MaxSize == Q.front) return false;
    Q.data[Q.rear] = x;
    Q.rear = (Q.rear + 1) % MaxSize;
    return true;
}
bool DeQueue(SqQueue &Q, ElemType &x) {
    if (Q.front == Q.rear) return false;
    x = Q.data[Q.front];
    Q.front = (Q.front + 1) % MaxSize;
    return true;
}
bool GetHead(SqQueue Q, ElemType &x) {
    if (IsEmpty(Q)) return false;
    x = Q.data[Q.front];
    return true;
}
int Length(SqQueue Q) { return (Q.rear - Q.front + MaxSize) % MaxSize; }

struct LinkNode { ElemType data; LinkNode *next; };
struct LinkQueue { LinkNode *front, *rear; };
bool InitQueue(LinkQueue &Q) {
    Q.front = Q.rear = (LinkNode *)std::malloc(sizeof(LinkNode));
    if (!Q.front) return false;
    Q.front->next = nullptr;
    return true;
}
bool IsEmpty(LinkQueue Q) { return Q.front == Q.rear; }
bool EnQueue(LinkQueue &Q, ElemType x) {
    LinkNode *s = (LinkNode *)std::malloc(sizeof(LinkNode));
    if (!s) return false;
    s->data = x;
    s->next = nullptr;
    Q.rear->next = s;
    Q.rear = s;
    return true;
}
bool DeQueue(LinkQueue &Q, ElemType &x) {
    if (Q.front == Q.rear) return false;
    LinkNode *p = Q.front->next;
    x = p->data;
    Q.front->next = p->next;
    if (Q.rear == p) Q.rear = Q.front;
    std::free(p);
    return true;
}
void DestroyQueue(LinkQueue &Q) {
    while (Q.front) { auto p = Q.front; Q.front = p->next; std::free(p); }
    Q.rear = nullptr;
}

// 不带头结点版本，另用类型名防止混淆。
struct NoHeadQueue { LinkNode *front, *rear; };
void InitQueue(NoHeadQueue &Q) { Q.front = Q.rear = nullptr; }
bool EnQueue(NoHeadQueue &Q, ElemType x) {
    LinkNode *s = (LinkNode *)std::malloc(sizeof(LinkNode));
    if (!s) return false;
    s->data = x; s->next = nullptr;
    if (!Q.front) Q.front = Q.rear = s;
    else { Q.rear->next = s; Q.rear = s; }
    return true;
}
bool DeQueue(NoHeadQueue &Q, ElemType &x) {
    if (!Q.front) return false;
    LinkNode *p = Q.front;
    x = p->data;
    Q.front = p->next;
    if (Q.rear == p) Q.rear = nullptr;
    std::free(p);
    return true;
}
// 双端队列补充：仍牺牲一个单元，front 是首元素位置，rear 是下一空位。
bool PushFront(SqQueue &Q, ElemType x) {
    if ((Q.rear + 1) % MaxSize == Q.front) return false;
    Q.front = (Q.front - 1 + MaxSize) % MaxSize;
    Q.data[Q.front] = x;
    return true;
}
bool PopBack(SqQueue &Q, ElemType &x) {
    if (IsEmpty(Q)) return false;
    Q.rear = (Q.rear - 1 + MaxSize) % MaxSize;
    x = Q.data[Q.rear];
    return true;
}
int main() {
    SqQueue Q; InitQueue(Q); int x;
    for (int i = 0; i < 9; ++i) assert(EnQueue(Q, i));
    assert(!EnQueue(Q, 99) && Length(Q) == 9);
    for (int i = 0; i < 5; ++i) assert(DeQueue(Q, x) && x == i);
    for (int i = 9; i < 14; ++i) assert(EnQueue(Q, i));
    for (int i = 5; i < 14; ++i) assert(DeQueue(Q, x) && x == i);
    assert(!DeQueue(Q, x));
    assert(PushFront(Q, 5) && PopBack(Q, x) && x == 5);
    LinkQueue L; assert(InitQueue(L));
    assert(EnQueue(L, 7) && DeQueue(L, x) && x == 7 && L.rear == L.front);
    assert(EnQueue(L, 8) && DeQueue(L, x) && x == 8);
    DestroyQueue(L);
    NoHeadQueue H; InitQueue(H);
    assert(EnQueue(H, 2) && DeQueue(H, x) && !H.rear && !H.front);
    std::cout << "queue: OK\n";
}
```
