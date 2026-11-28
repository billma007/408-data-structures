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
