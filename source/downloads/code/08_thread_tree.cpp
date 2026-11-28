#include <cassert>
#include <iostream>
#include <string>
typedef struct ThreadNode {
    char data;
    struct ThreadNode *lchild, *rchild;
    int ltag, rtag;
} ThreadNode, *ThreadTree;

void ThreadVisit(ThreadTree p, ThreadTree &pre) {
    if (!p->lchild) { p->lchild = pre; p->ltag = 1; }
    if (pre && !pre->rchild) { pre->rchild = p; pre->rtag = 1; }
    pre = p;
}
void InThread(ThreadTree p, ThreadTree &pre) {
    if (p) {
        InThread(p->lchild, pre);
        ThreadVisit(p, pre);
        InThread(p->rchild, pre);
    }
}
void PreThread(ThreadTree p, ThreadTree &pre) {
    if (p) {
        ThreadVisit(p, pre);
        if (p->ltag == 0) PreThread(p->lchild, pre);
        // 当前结点刚访问完，其右指针还没有被后继改成线索。
        if (p->rtag == 0) PreThread(p->rchild, pre);
    }
}
void PostThread(ThreadTree p, ThreadTree &pre) {
    if (p) {
        PostThread(p->lchild, pre);
        PostThread(p->rchild, pre);
        ThreadVisit(p, pre);
    }
}
void CreateThread(ThreadTree T, int mode) {
    // 只对 ltag=rtag=0 的普通树做一次线索化。
    ThreadTree pre = nullptr;
    if (!T) return;
    if (mode == 0) InThread(T, pre);
    else if (mode == 1) PreThread(T, pre);
    else PostThread(T, pre);
    if (!pre->rchild) pre->rtag = 1;
}
ThreadNode *Firstnode(ThreadNode *p) {
    if (!p) return nullptr;
    while (p->ltag == 0) p = p->lchild;
    return p;
}
ThreadNode *Nextnode(ThreadNode *p) {
    if (!p) return nullptr;
    if (p->rtag == 0) return Firstnode(p->rchild);
    return p->rchild;
}
ThreadNode *Lastnode(ThreadNode *p) {
    if (!p) return nullptr;
    while (p->rtag == 0) p = p->rchild;
    return p;
}
ThreadNode *Prenode(ThreadNode *p) {
    if (!p) return nullptr;
    if (p->ltag == 0) return Lastnode(p->lchild);
    return p->lchild;
}
ThreadTree NewTree() {
    ThreadTree b = new ThreadNode{'B', nullptr, nullptr, 0, 0};
    ThreadTree c = new ThreadNode{'C', nullptr, nullptr, 0, 0};
    return new ThreadNode{'A', b, c, 0, 0};
}
void Destroy(ThreadTree &T) {
    if (!T) return;
    if (T->ltag == 0) Destroy(T->lchild);
    if (T->rtag == 0) Destroy(T->rchild);
    delete T;
    T = nullptr;
}
int main() {
    ThreadTree T = NewTree();
    CreateThread(T, 0);
    std::string s;
    for (auto p = Firstnode(T); p; p = Nextnode(p)) s += p->data;
    assert(s == "BAC"); s.clear();
    for (auto p = Lastnode(T); p; p = Prenode(p)) s += p->data;
    assert(s == "CAB"); Destroy(T);
    T = NewTree(); CreateThread(T, 1);
    assert(T->lchild->lchild == T && T->lchild->ltag == 1);
    Destroy(T);
    T = NewTree(); CreateThread(T, 2);
    assert(T->rchild->rchild == T && T->rchild->rtag == 1);
    Destroy(T);
    CreateThread(nullptr, 0);
    std::cout << "thread tree: OK\n";
}
