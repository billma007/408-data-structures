#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <stack>
#include <stdexcept>
#include <string>
typedef struct BiTNode {
    char data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

std::string result;
void visit(BiTree T) { result += T->data; }
void PreOrder(BiTree T) {
    if (T != nullptr) {
        visit(T);
        PreOrder(T->lchild);
        PreOrder(T->rchild);
    }
}
void InOrder(BiTree T) {
    if (T != nullptr) {
        InOrder(T->lchild);
        visit(T);
        InOrder(T->rchild);
    }
}
void PostOrder(BiTree T) {
    if (T != nullptr) {
        PostOrder(T->lchild);
        PostOrder(T->rchild);
        visit(T);
    }
}
int treeDepth(BiTree T) {
    if (!T) return 0;
    int l = treeDepth(T->lchild), r = treeDepth(T->rchild);
    return l > r ? l + 1 : r + 1;
}
void LevelOrder(BiTree T) {
    if (!T) return; // 补充讲义未写的空树保护。
    // queue 只替代前章已写过的辅助队列，遍历步骤与讲义一致。
    std::queue<BiTree> Q;
    Q.push(T);
    while (!Q.empty()) {
        BiTree p = Q.front(); Q.pop();
        visit(p);
        if (p->lchild) Q.push(p->lchild);
        if (p->rchild) Q.push(p->rchild);
    }
}
void InOrderNonrecursive(BiTree T) {
    std::stack<BiTree> S;
    BiTree p = T;
    while (p || !S.empty()) {
        if (p) { S.push(p); p = p->lchild; }
        else {
            p = S.top(); S.pop();
            visit(p);
            p = p->rchild;
        }
    }
}
void PreOrderNonrecursive(BiTree T) {
    std::stack<BiTree> S;
    BiTree p = T;
    while (p || !S.empty()) {
        if (p) { visit(p); S.push(p); p = p->lchild; }
        else { p = S.top(); S.pop(); p = p->rchild; }
    }
}
void PostOrderNonrecursive(BiTree T) {
    std::stack<BiTree> S;
    BiTree p = T, last = nullptr;
    while (p || !S.empty()) {
        if (p) { S.push(p); p = p->lchild; }
        else {
            BiTree q = S.top();
            if (q->rchild && last != q->rchild) p = q->rchild;
            else { visit(q); last = q; S.pop(); }
        }
    }
}
void DestroyTree(BiTree &T) {
    if (!T) return;
    DestroyTree(T->lchild);
    DestroyTree(T->rchild);
    delete T;
    T = nullptr;
}
// 补充建树函数：先序字符串中的 # 表示空子树。
BiTree Create(const std::string &s, std::size_t &i) {
    if (i >= s.size()) throw std::invalid_argument("incomplete preorder");
    char c = s[i++];
    if (c == '#') return nullptr;
    BiTree T = new BiTNode{c, nullptr, nullptr};
    try { T->lchild = Create(s, i); T->rchild = Create(s, i); }
    catch (...) { DestroyTree(T); throw; }
    return T;
}
// 先序+中序重建：要求序列合法、结点标记互不相同。
BiTree Rebuild(const std::string &pre, int pl, int pr,
               const std::string &in, int il, int ir) {
    if (pl > pr) return nullptr;
    char root = pre[pl];
    int k = il;
    while (k <= ir && in[k] != root) ++k;
    assert(k <= ir);
    int leftSize = k - il;
    BiTree T = new BiTNode{root, nullptr, nullptr};
    T->lchild = Rebuild(pre, pl + 1, pl + leftSize, in, il, k - 1);
    T->rchild = Rebuild(pre, pl + leftSize + 1, pr, in, k + 1, ir);
    return T;
}
int main() {
    std::size_t i = 0;
    BiTree T = Create("ABD##E##C#F##", i);
    result.clear(); PreOrder(T); assert(result == "ABDECF");
    result.clear(); InOrder(T); assert(result == "DBEACF");
    result.clear(); PostOrder(T); assert(result == "DEBFCA");
    result.clear(); LevelOrder(T); assert(result == "ABCDEF");
    result.clear(); InOrderNonrecursive(T); assert(result == "DBEACF");
    result.clear(); PreOrderNonrecursive(T); assert(result == "ABDECF");
    result.clear(); PostOrderNonrecursive(T); assert(result == "DEBFCA");
    assert(treeDepth(T) == 3 && treeDepth(nullptr) == 0);
    BiTree U = Rebuild("ABDECF", 0, 5, "DBEACF", 0, 5);
    result.clear(); PostOrder(U); assert(result == "DEBFCA");
    result.clear(); LevelOrder(nullptr); assert(result.empty());
    DestroyTree(T); DestroyTree(U);
    std::cout << "binary tree: OK\n";
}
