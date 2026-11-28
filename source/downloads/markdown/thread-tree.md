# 08 线索二叉树

## [用户材料] 本章课件与代码来源

《5.3.2_2 二叉树的线索化.pdf》，PDF 第 5、7、11、13 页。

《5.3.2_3 在线索二叉树中找前驱后继.pdf》，PDF 第 4、6 页。

## 模型讲解

### 1. 线索解决的是哪一个问题

普通二叉树只能顺着孩子走，中序遍历中的前驱/后继并不总是自己的直接孩子。利用原来为空的孩子指针保存前驱或后继地址，可以减少寻找时的绕路。

`ltag=0` 表示 lchild 是孩子，`ltag=1` 表示 lchild 是前驱线索；rtag 同理，1 表示后继线索。线索化前所有 tag 初始化为 0。tag 是“怎么解释这个地址”的标志，不是“孩子个数”。

补充三结点树 A 的左右孩子为 B/C；中序顺序 B,A,C，目标线索有 B 的后继指 A，C 的前驱指 A。原来存在的孩子指针不能被覆盖。

### 2. 中序线索化 InThread：多带一个 pre

pre 是“刚刚访问过的结点”，初始为空。遍历到当前 p 时：

1. 先中序处理左子树。
2. 若 p 左孩子为空，令 `p->lchild=pre,ltag=1`，记录 p 的前驱。
3. 若 pre 存在且它的右孩子为空，令 `pre->rchild=p,rtag=1`，记录前驱的后继。
4. `pre=p`，让当前结点成为下一次的前驱。
5. 中序处理右子树。

pre 必须在整个遍历过程中连续更新，引用参数 `ThreadTree &pre` 正是为了把递归调用产生的新前驱带回。若每次只改自己的指针副本，父层会继续用旧 pre，线索连接就错了。

完整程序把第2-4步封装成 ThreadVisit，等价于课件中重复的三段代码。CreateThread 的包装负责把 pre 清空及处理最后一个结点；不能让上一次树的 pre 残留到下一次。

### 3. 为什么先序线索化容易无限递归

先序先访问自己，可能已经把原来为空的 lchild 改成指向前驱的线索。再无条件 `PreThread(p->lchild)`，就会沿线索走回去。

因此先序必须只对子树递归：`ltag==0` 才递归左孩子；完整程序对右侧也加 tag 判断。后序的顺序是先左右、再线索化自己，当前层递归孩子时还没有把自己的空指针改成线索。

**三种线索化是三种不同结构的创建方式，不是在同一棵已线索化树上连续做三次。** 本代码每次重新建普通树后只线索化一次。

### 4. 中序找后继：两种情况各自回答什么

- `rtag==1`：rchild 本来就存后继，直接返回。
- `rtag==0`：有真实右子树，后继是右子树的中序第一个结点；沿左孩子走到没有真实左孩子处。这就是 Firstnode。

补充例子中 A 的后继为 C；如果 C 还有左孩子 D，A 的后继就变为 D，不能永远写 `return p->rchild`。

找前驱完全对称：ltag=1 直接读线索；否则去左子树，沿真实右孩子走到 Lastnode。

### 5. 利用线索做遍历和销毁

正向中序：从 Firstnode(T) 开始，不断 Nextnode，直到空指针。逆中序：从 Lastnode(T) 开始，不断 Prenode。开始函数补了空树保护。

销毁时也只递归 tag=0 的真实孩子，不能顺着线索再次销毁祖先。线索中的地址不额外拥有一个结点，不需要为同一对象释放两次。

线索化 O(n) 时间、递归栈 O(h)。单次找前驱/后继最坏 O(h)，但整次线索遍历 O(n)、额外空间 O(1)。不要把“有直接线索的情况 O(1)”扩大成“每一个后继查询始终 O(1)”或“所有线索化过程 O(1) 空间”。

## 完整代码与运行入口

独立源码：[08_thread_tree.cpp](../code/08_thread_tree.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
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
```
