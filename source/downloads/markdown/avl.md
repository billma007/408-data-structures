# 14 平衡二叉树AVL

## [用户材料] 本章课件与代码来源

《7.3.2_1 平衡二叉树.pdf》，PDF 第 5、9、15、20、25 页。

《7.3.2_2 平衡二叉树的删除.pdf》，PDF 第 18、21、49 页。

## 模型讲解

### 1. 平衡增加了什么限制

AVL 先是一棵BST，再要求每个结点左右子树高度之差不超过1。定义平衡因子 BF=左高-右高，合法值为-1、0、1。不是“整棵树根的左右差不超过1”就足够。

课件给了四种失衡类型、旋转接线和操作过程，没有完整插删程序。本章是**按讲义旋转规则补充实现**。结点增加height字段以便O(1)取得已保存高度；空树高0、叶子高1，与二叉树章一致。

### 2. 先只写高度维护

`H(T)` 在空指针时返回0，否则读height；`Update(T)` 把height设为左右高度较大者+1。不能只用旧height判断刚修改后的树，递归返回时必须更新。

BF函数返回左右高度之差，只在T非空时调用。把“查高度”和“查关键字”分开：一个描述形状，一个描述有序关系。

### 3. 右旋：把左孩子提上来，保住中间子树

讲义先说明这种接线。设f是失衡根，p=f左孩子，BR为p右子树：

```text
          f                   p
         / \                 / \
        p   AR   右旋后     BL   f
       / \                     / \
      BL BR                   BR AR
```

1. 保存p=f->lchild。
2. `f->lchild=p->rchild`，先把BR接成f左子树。
3. `p->rchild=f`，f成为p右孩子。
4. 先Update(f)，再Update(p)，返回新根p。

原来 `BL<p<BR<f<AR`，旋后关系仍成立，所以保持BST有序。若漏BR接线，BR整棵子树会丢失。高度先更新下层f，p才能用到正确的f高度。

左旋完全对称：提右孩子p，把p原左子树交给f右边，再令p左孩子=f，更新f再p。

### 4. 四种失衡先看路径，再选旋转

L/R描述从失衡根走向增高部分的方向，不是“用哪种旋转”的缩写。

| 类型 | 最小补充输入例 | 失衡根看到的情况 | 调整 |
| --- | --- | --- | --- |
| LL | 3,2,1 | 左孩子的左侧更高 | 对根右旋 |
| RR | 1,2,3 | 右孩子的右侧更高 | 对根左旋 |
| LR | 3,1,2 | 左孩子的右侧更高 | 左孩子先左旋，再根右旋 |
| RL | 1,3,2 | 右孩子的左侧更高 | 右孩子先右旋，再根左旋 |

四个例子最后根均为2、左右为1和3。先亲手画这四组，再读Balance的条件就容易了。

### 5. Balance 把四种情况写成判断

先Update(T)。若BF(T)>1，说明左边过高；若左孩子BF<0，先对左孩子左旋处理LR，再对T右旋。否则直接右旋处理LL方向。

若BF(T)<-1，说明右边过高；若右孩子BF>0，先右旋右孩子处理RL，再左旋T。其余情况无需转，返回T。

删除时可能出现“重侧孩子BF=0”，本实现归入单旋分支，这是必须保留的边界。若把条件写成只匹配BF恰好1/-1，删除可能漏修。

### 6. 插入：BST递归后，接住新的子树根

空树创建height=1的叶子；按大小递归插左/右；重复值原样返回。关键写法是：

```cpp
T->lchild = Insert(T->lchild, key); // 右边同理
return Balance(T);
```

Insert可能经过旋转，返回的根地址不一定是原根。外部也要 `T=Insert(T,key)`，不能丢返回值。递归返回顺序自然从新结点向祖先更新，实现课件寻找最小不平衡子树再调整的过程。

插入时最下面失衡子树修复后高度恢复，祖先通常无需再旋，但仍检查它们无害且逻辑统一。

### 7. 删除：先按BST删，沿途继续修复

先比较找到目标；有两个孩子时用后继key替代并继续删后继；没有或只有一个孩子时让孩子顶替。然后 `return Balance(T)`，T被删空时Balance直接返回空。

删除可能让子树变矮，修复后还可能继续影响上层，所以不能像插入那样仅凭第一次旋转就停止整个返回检查。课件第21页特别讲了“不平衡向上传递”。

### 8. 写完怎样检验

先检查四个三结点旋转例；再检查中序等于集合排序，并从下往上重新计算实际高度，要求每个结点 `abs(左高-右高)<=1`，保存height也一致。代码用5000次混合插删对照set，删除和重复插入都覆盖。

AVL高度O(log n)，查找/插入/删除O(log n)，单次旋转O(1)，递归辅助空间O(log n)。不要每个结点都重新递归算左右高度再平衡，否则就不是本实现的这个效率。

## 完整代码与运行入口

独立源码：[14_avl.cpp](../code/14_avl.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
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
```
