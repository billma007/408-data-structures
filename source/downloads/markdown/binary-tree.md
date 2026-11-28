# 07 二叉树

## [用户材料] 本章课件与代码来源

《5.2.2 二叉树的存储结构.pdf》，PDF 第 8、10 页。

《5.3.1_1 二叉树的先中后序遍历.pdf》，PDF 第 8-10、21-22 页。

《5.3.1_2 二叉树的层次遍历.pdf》，PDF 第 3 页。

《5.3.1_3 由遍历序列构造二叉树.pdf》，PDF 第 7-12 页。

## 模型讲解

### 1. 结点定义：一个数据、两个孩子地址

二叉树每个结点最多两个孩子，并且左、右位置不同。沿用讲义二叉链表 `data,lchild,rchild`；`BiTree` 是结点指针的别名。空树 `T=nullptr`，不是申请一个数据为 0 的“空结点”。

本章补充小树如下；图中左右就是左、右孩子，无连线的位置表示空子树。

```text
        A
       / \
      B   C
     / \   \
    D   E   F
```

写遍历前先回答：visit 是“处理当前结点数据”，递归是“交给子树去处理”。visit 可以打印、收集、计数，不等于递归本身。代码把 visit 写为把字母追加到 result，方便验证顺序。

### 2. 先序 PreOrder：根、左、右

1. 写 `if(T!=nullptr)`，空树什么也不做。
2. `visit(T)`，先处理自己。
3. `PreOrder(T->lchild)`，完整处理左子树。
4. `PreOrder(T->rchild)`，再完整处理右子树。

补充推演：访问 A → 调左子树 B → 访问 B → D → 空左、空右返回 → E → 回 A → C → F。结果 `ABDECF`。函数从左子树返回后继续执行右子树那一行，不会再访问 A 一次。

### 3. 中序 InOrder：左、根、右

保持空树判断，将 visit 放在两次递归之间。A 的左子树必须全部结束，才访问 A。小树得到 `DBEACF`。不要把“先遍历左边”理解成“只访问左孩子 B”，必须先完成以 B 为根的整棵子树。

### 4. 后序 PostOrder：左、右、根

visit 移到最后。两个孩子的工作都完成才处理当前根，结果 `DEBFCA`。销毁树也适合后序：先释放两棵子树，再释放自己；若先释放根再读它的孩子地址，就是读已释放对象。

课件第 10 页标题说明中把后序函数名写成了 InOrder，代码本身是 PostOrder；这里使用正确名称。

### 5. 高度 treeDepth：把递归返回值接回来

先约定空树高 0、单结点树高 1，这与课件按层数计高一致。分别计算 `l=treeDepth(lchild)`、`r=treeDepth(rchild)`，返回 `max(l,r)+1`。

补充小树：D/E/F 都返回 1，B/C 返回 2，A 返回 3。`+1` 加的是当前这一层。不要把叶结点返回 0 的“按边数计高”版本混到这里。

三种递归遍历和高度均 O(n) 时间，辅助调用栈 O(h)，h 是树高；退化成链时可达到 O(n)。

### 6. 层次遍历 LevelOrder：队列里存结点地址

按课件：初始化辅助队列 → 根入队 → 每次出队一个 p 并 visit → 左孩子存在就入队 → 右孩子存在就入队 → 队空结束。

补充小树的队列状态，下列从**队首到队尾**排列：

| 刚完成的操作 | 队列 | 已访问 |
| --- | --- | --- |
| A 入队 | A | 空 |
| A 出队，B/C 入队 | B,C | A |
| B 出队，D/E 入队 | C,D,E | AB |
| C 出队，F 入队 | D,E,F | ABC |
| 依次出 D/E/F | 空 | ABCDEF |

课件把链队列的数据域改为 `BiTNode*`；完整程序为缩短重复，显式使用同等语义的 `std::queue<BiTree>`。队中是地址，不是把结点连同整棵子树复制进去。另补 `if(!T)return`，避免空根入队后非法读取。

层序 O(n) 时间，队列空间最坏 O(n)。

### 7. 非递归遍历：把系统调用栈写成自己的栈

本节是补充实现，保留同一遍历次序。

中序写法先抓住一个状态：“p 是接下来准备深入的子树；栈保存尚未完成的祖先”。p 非空时压栈并向左；p 为空时弹出最近祖先、访问，再转其右子树。

小树开始 `压A→压B→压D→遇空→弹D访问→D右为空→弹B访问→转E`。这与递归返回的顺序相同。

先序只把 visit 提到“压栈、向左”之前。后序要多记 `last`：栈顶 q 的右子树若存在且还未访问，就转右；否则才访问并弹 q。`last` 保存**最近完成访问的结点地址**，用来确认右子树是否已经完成。

三版都必须用 `p非空 || 栈非空` 作外层条件，仅写 p 非空会在第一次向左走到空时过早停止。时间 O(n)，栈空间 O(h)。

### 8. 从遍历序列建树：先定位根，再分区间

课件第 7-12 页用前序+中序演示；以下 Rebuild 是将该过程编码的补充实现，前提是序列合法且结点标记互不相同。

1. 参数是两段闭区间：前序 `[pl,pr]`，中序 `[il,ir]`。
2. 空区间 `pl>pr` 返回空树。
3. 前序第一个 `pre[pl]` 是根，在中序找到位置 k。
4. 左子树长度 `leftSize=k-il`；前序紧随根的 leftSize 个属于左子树，其余属于右子树。
5. 对两边区间重复这个过程，并把返回的根地址接到 lchild/rchild。

补充例子：`pre=ABDECF,in=DBEACF`；A 在中序下标3，左边3个字符 DBE，因此前序根后3个 BDE 属于左子树。不能在前序中仅凭“字符位置一半”来分左右。

每层线性找根，本实现最坏 O(n²)，调用栈 O(h)；课件的唯一确定结论还需要不重复且合法的标记。另有带 `#` 空树标记的先序建树 Create，这是配套造示例树的方法，不是声称普通前序单独能唯一重建。

### 9. 建议复写次序

结点 → 三种递归遍历 → 高度 → 层序 → 中序非递归 → 前/后序非递归 → 重建。用同一棵小树对照递归与非递归输出；再试空树、仅根、只有左孩子、只有右孩子。

## 完整代码与运行入口

独立源码：[07_binary_tree.cpp](../code/07_binary_tree.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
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
```
