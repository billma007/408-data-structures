# 13 二叉排序树BST

## [用户材料] 本章课件与代码来源

《7.3.1 二叉排序树.pdf》，PDF 第 3、7-10、14 页。

## 模型讲解

### 1. 先把有序规则教会

BST 的任一结点都满足：左子树全部关键字<自身，右子树全部关键字>自身，并且两边也分别是BST。这里按讲义不存重复关键字。

```text
        50
       /  \
     26    66
    / \   / \
   21 30 60 70
```

这个性质让一次比较就能排除整棵子树。它不是“只要求两个直接孩子满足大小关系”；例如把60放在26的右孩子，即便60>26，也违反整棵左子树必须<50。

### 2. 非递归查找 BST_Search

T 是“当前候选子树根”。先写 `while(T && key!=T->key)`；小于当前根就 `T=T->lchild`，大于就去右边；最后返回 T，命中为地址，失败为空。

补充查30：50→26→30；查28：50→26→30→空。移动的是当前指针，树结构不改变。不能在查找中给 T->lchild 赋值，那会改树。

递归 BSTSearch 做相同判断：空返回空；相等返回T；其他返回相应子树的查找结果。递归调用前的 `return` 不能漏，否则找到的地址带不回上层。

### 3. 递归插入 BST_Insert：空位置就是落点

1. 空树时申请结点，把 key写为k，两孩子设空，返回1。
2. k等于当前key，返回0表示重复。
3. 小于则插入左子树，大于则插入右子树。

参数 `BSTree &T` 能直接修改父结点保存的孩子地址；因此递归到 `T->lchild` 为NULL时，新结点会真正接到父结点。若只传指针副本，即使申请出结点，上层的空孩子仍可能没有被改。

补充在上图插28：50左→26右→30左空，创建28。它开始时一定是叶结点。构造整棵树只是初始化空树，再按输入顺序反复插入；顺序不同可能得到不同形状，查找效率也不同。

### 4. 删除先找到目标，再分三种情形

课件用图讲删除，BST_Delete 是按其三类情形补充的实现。

**叶结点**：把指向它的入口改空并释放。**只有一个孩子**：让唯一子树根顶替它的入口。两者可以统一写成 `T = T->lchild ? T->lchild : T->rchild`，原结点先用 q保存以便释放。

**两个孩子**：找右子树最小值（中序后继），把其key复制到当前结点，再递归删除右子树中那个后继。后继没有左孩子，因此最终能归到前两类。

补充删除50：右子树最左结点60，复制60到原根，再删原来的60叶子。不是把所有66以下结点整体搬到根。

课件第14页右侧有一句“后继结点一定没有右子树”，应为**一定没有左子树**；它仍可能有右孩子，删除时要把这个右孩子接上。本实现按这个正确规则处理。

### 5. 为什么用中序检查

左小、根中、右大，因此中序遍历应该严格递增。删除、插入后输出序列可与已知集合对照；只看根大小无法证明子树都合法。

查找和插入时间O(h)，递归空间O(h)，循环查找辅助空间O(1)。BST若因递增输入退化成链，h可为n；不能一看到“树”就写O(log n)。这正是下一章要维护平衡的原因。

## 完整代码与运行入口

独立源码：[13_bst.cpp](../code/13_bst.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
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
```
