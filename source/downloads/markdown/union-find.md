# 10 并查集

## [用户材料] 本章课件与代码来源

《5.5.2_1 并查集.pdf》，PDF 第 12-13、19 页。

《5.5.2_2 并查集的进一步优化.pdf》，PDF 第 7、9 页。

## 模型讲解

### 1. 先分清元素、根和集合

并查集回答两件事：某个元素属于哪个集合（Find），两个集合怎样合并（Union）。用森林表示集合，每棵树一个集合；不关心它是否是二叉树。

S[x] 是元素 x 的父结点下标；S[x]<0 表示 x 为根。初始化每个位置 -1，表示每个元素独自成一个集合。编号从0开始。

### 2. 基本 Find：一直沿父亲走

先检查 S[x]：非负就不是根，令 x=S[x]；负值才停止并返回 x。判断写 `>=0`，因为父亲完全可能是编号0。

补充例子：`S=[-1,0,1,-1]`，Find(2) 走 2→1→0，返回0；元素3单独返回3。返回的是集合代表**下标0**，不是返回 S[0] 的 -1。

### 3. 基本 Union：接的是两个根

若 Root1、Root2 是不同集合的根，可令 S[Root2]=Root1。不能把任意元素的父指针改过去：那可能只移动子树，破坏原集合关系。

调用前总是先 `a=Find(x),b=Find(y)`，比较 a/b；若相同就已经在一个集合。完整程序用 Merge 封装这一顺序。

### 4. 按大小合并：负值多了含义

讲义进一步约定根的负值绝对值为集合元素数。例如 -5 比 -2 表示更大的集合。

先选大集合的根 → 把两个负数相加存到它 → 小集合根的 S 改成大根编号。若 S[Root2]>S[Root1]，例如 -2>-5，那么 Root2 反而较小；不能按整数大小直觉判断。

基本 Union 不维护负的大小，优化 Union 要维护。**不要先用基本版合并，再拿那些根值当真实大小执行优化版。** 代码为对照保留两版，实际演示用两份分别初始化的数组。

### 5. 路径压缩：两次走路，各有职责

按课件两遍写法：

1. `root=x`，沿 S 找到真正根 root。
2. 从原 x 再走一次，把沿途每个结点直接接到 root。
3. 改写 S[x] 前，先 `t=S[x]` 保存旧父亲；改完后用 x=t 继续原路径。

```text
压缩前：3 → 2 → 1 → 0(根)
压缩后：3 ─┐
        2 ─┼→ 0(根)
        1 ─┘
```

它只改同集合内部的父指针，不改变元素归属，也不改变根统计的集合大小。若不保存 t，直接改 S[x] 后再用它前进，会立刻跳到根，漏压中间结点。

### 6. 复杂度与图算法中的用途

普通 Find 最坏 O(n)。只按大小合并时树高 O(log n)。按大小合并与路径压缩结合，对一串操作的**摊还**代价可达 O(α(n))；这是对整个操作序列的均摊描述，不能把课件简写的 α(n) 当成每次操作的最坏树高保证。

Kruskal 对边(u,v)先 Find 两端：根相同意味着已有路径，再加边形成环；根不同才能选边并 Union。先学完这里，再写最小生成树的判环部分。

## 完整代码与运行入口

独立源码：[10_union_find.cpp](../code/10_union_find.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <iostream>
const int SIZE = 13;
void Initial(int S[]) {
    for (int i = 0; i < SIZE; ++i) S[i] = -1;
}
int FindBasic(int S[], int x) {
    while (S[x] >= 0) x = S[x];
    return x;
}
void UnionBasic(int S[], int Root1, int Root2) {
    // 参数必须已是不同集合的根；此版本负值只作根标记。
    if (Root1 != Root2) S[Root2] = Root1;
}
int Find(int S[], int x) {
    int root = x;
    while (S[root] >= 0) root = S[root];
    while (x != root) {
        int t = S[x];
        S[x] = root;
        x = t;
    }
    return root;
}
void Union(int S[], int Root1, int Root2) {
    // 优化版：根的负值绝对值表示集合大小。
    if (Root1 == Root2) return;
    if (S[Root2] > S[Root1]) {
        S[Root1] += S[Root2];
        S[Root2] = Root1;
    } else {
        S[Root2] += S[Root1];
        S[Root1] = Root2;
    }
}
bool Merge(int S[], int x, int y) {
    int a = Find(S, x), b = Find(S, y);
    if (a == b) return false;
    Union(S, a, b);
    return true;
}
int main() {
    int S[SIZE]; Initial(S);
    assert(Merge(S, 0, 1) && Merge(S, 2, 3) && Merge(S, 0, 2));
    assert(Find(S, 0) == Find(S, 3));
    assert(!Merge(S, 1, 3) && S[Find(S, 1)] == -4);
    assert(Find(S, 4) != Find(S, 0));
    int P[SIZE]; Initial(P);
    UnionBasic(P, 0, 1); UnionBasic(P, 2, 0);
    assert(FindBasic(P, 1) == 2);
    assert(Find(P, 1) == 2 && P[1] == 2);
    std::cout << "union-find: OK\n";
}
```
