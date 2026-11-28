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
