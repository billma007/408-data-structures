#include <cassert>
#include <cstdlib>
#include <iostream>
#include <vector>
typedef struct BSTNode {
    int key;
    struct BSTNode *lchild, *rchild;
} BSTNode, *BSTree;
BSTNode *BST_Search(BSTree T, int key) {
    while (T && key != T->key) {
        if (key < T->key) T = T->lchild;
        else T = T->rchild;
    }
    return T;
}
BSTNode *BSTSearch(BSTree T, int key) {
    if (!T || key == T->key) return T;
    if (key < T->key) return BSTSearch(T->lchild, key);
    return BSTSearch(T->rchild, key);
}
int BST_Insert(BSTree &T, int k) {
    if (!T) {
        T = (BSTNode *)std::malloc(sizeof(BSTNode));
        if (!T) return 0;
        T->key = k; T->lchild = T->rchild = nullptr;
        return 1;
    }
    if (k == T->key) return 0;
    if (k < T->key) return BST_Insert(T->lchild, k);
    return BST_Insert(T->rchild, k);
}
void Create_BST(BSTree &T, const int str[], int n) {
    T = nullptr;
    for (int i = 0; i < n; ++i) BST_Insert(T, str[i]);
}
bool BST_Delete(BSTree &T, int key) {
    // 按讲义的三个删除情形补充实现。
    if (!T) return false;
    if (key < T->key) return BST_Delete(T->lchild, key);
    if (key > T->key) return BST_Delete(T->rchild, key);
    if (T->lchild && T->rchild) {
        BSTNode *p = T->rchild;
        while (p->lchild) p = p->lchild; // 后继是右子树中最小的。
        T->key = p->key;
        return BST_Delete(T->rchild, p->key);
    }
    BSTNode *q = T;
    T = T->lchild ? T->lchild : T->rchild;
    std::free(q);
    return true;
}
void InOrder(BSTree T, std::vector<int> &out) {
    if (!T) return;
    InOrder(T->lchild, out); out.push_back(T->key); InOrder(T->rchild, out);
}
void Destroy(BSTree &T) {
    if (!T) return;
    Destroy(T->lchild); Destroy(T->rchild); std::free(T); T = nullptr;
}
int main() {
    BSTree T; int a[] = {50, 26, 66, 21, 30, 60, 70}; Create_BST(T, a, 7);
    assert(!BST_Insert(T, 50) && BST_Search(T, 30) == BSTSearch(T, 30));
    assert(!BST_Search(T, 99) && !BST_Delete(T, 99));
    assert(BST_Delete(T, 50) && BST_Delete(T, 21) && BST_Delete(T, 26));
    std::vector<int> v; InOrder(T, v); assert((v == std::vector<int>{30, 60, 66, 70}));
    Destroy(T); assert(!T);
    std::cout << "BST: OK\n";
}
