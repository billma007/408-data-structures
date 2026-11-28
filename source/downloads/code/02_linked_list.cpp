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
