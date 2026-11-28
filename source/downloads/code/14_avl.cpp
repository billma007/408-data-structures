#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <vector>
// 补充实现：按讲义 LL/RR/LR/RL 调整，height 是实现辅助字段。
struct AVLNode { int key, height; AVLNode *lchild, *rchild; };
using AVLTree = AVLNode *;
int H(AVLTree T) { return T ? T->height : 0; }
void Update(AVLTree T) { T->height = 1 + std::max(H(T->lchild), H(T->rchild)); }
int BF(AVLTree T) { return H(T->lchild) - H(T->rchild); }
AVLTree R_Rotate(AVLTree f) {
    AVLTree p = f->lchild;
    f->lchild = p->rchild;
    p->rchild = f;
    Update(f); Update(p);
    return p;
}
AVLTree L_Rotate(AVLTree f) {
    AVLTree p = f->rchild;
    f->rchild = p->lchild;
    p->lchild = f;
    Update(f); Update(p);
    return p;
}
AVLTree Balance(AVLTree T) {
    if (!T) return T;
    Update(T);
    if (BF(T) > 1) {
        if (BF(T->lchild) < 0) T->lchild = L_Rotate(T->lchild); // LR
        return R_Rotate(T); // LL，或 LR 的第二步。
    }
    if (BF(T) < -1) {
        if (BF(T->rchild) > 0) T->rchild = R_Rotate(T->rchild); // RL
        return L_Rotate(T); // RR，或 RL 的第二步。
    }
    return T;
}
AVLTree Insert(AVLTree T, int key) {
    if (!T) return new AVLNode{key, 1, nullptr, nullptr};
    if (key < T->key) T->lchild = Insert(T->lchild, key);
    else if (key > T->key) T->rchild = Insert(T->rchild, key);
    else return T;
    return Balance(T);
}
AVLTree Erase(AVLTree T, int key) {
    if (!T) return nullptr;
    if (key < T->key) T->lchild = Erase(T->lchild, key);
    else if (key > T->key) T->rchild = Erase(T->rchild, key);
    else if (T->lchild && T->rchild) {
        AVLTree p = T->rchild;
        while (p->lchild) p = p->lchild;
        T->key = p->key;
        T->rchild = Erase(T->rchild, p->key);
    } else {
        AVLTree p = T;
        T = T->lchild ? T->lchild : T->rchild;
        delete p;
    }
    return Balance(T); // 删除后要沿返回路径逐层检查。
}
AVLTree Search(AVLTree T, int key) {
    while (T && T->key != key) T = key < T->key ? T->lchild : T->rchild;
    return T;
}
int Validate(AVLTree T, std::vector<int> &out) {
    if (!T) return 0;
    int l = Validate(T->lchild, out); out.push_back(T->key);
    int r = Validate(T->rchild, out);
    assert(std::abs(l - r) <= 1 && T->height == 1 + std::max(l, r));
    return 1 + std::max(l, r);
}
void Destroy(AVLTree &T) {
    if (!T) return;
    Destroy(T->lchild); Destroy(T->rchild); delete T; T = nullptr;
}
int main() {
    for (auto a : {std::vector<int>{3, 2, 1}, {1, 2, 3}, {3, 1, 2}, {1, 3, 2}}) {
        AVLTree T = nullptr;
        for (int x : a) T = Insert(T, x);
        assert(T->key == 2); Destroy(T);
    }
    AVLTree T = nullptr; std::set<int> ref; std::mt19937 rng(408);
    for (int i = 0; i < 5000; ++i) {
        int x = (int)(rng() % 300) - 150;
        if (rng() % 2) { T = Insert(T, x); ref.insert(x); }
        else { T = Erase(T, x); ref.erase(x); }
        std::vector<int> out; Validate(T, out);
        assert(out == std::vector<int>(ref.begin(), ref.end()));
        assert((Search(T, x) != nullptr) == (ref.count(x) != 0));
    }
    Destroy(T);
    std::cout << "AVL: OK\n";
}
