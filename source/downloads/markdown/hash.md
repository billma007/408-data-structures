# 16 散列表Hash

## [用户材料] 本章课件与代码来源

《7.5.3_1 处理冲突的方法_拉链法.pdf》，PDF 第 3 页。

《7.5.3_2 处理冲突的方法_开放定址法.pdf》，PDF 第 4、14 页。

## 模型讲解

### 1. 先把散列地址与关键字分开

散列函数H把key映射到表中位置。讲义例子 `H(key)=key%13`，表长13；1、14、27都映射到1，叫冲突。冲突不表示关键字相同。

本章先按讲义讲拉链，再讲开放定址和逻辑删除。课件主要是操作图，完整接口都是按这些规则补充。额外用 `(key%13+13)%13` 规范负关键字的下标；正关键字行为不变。

### 2. 拉链法查找：先定位桶，再沿链比关键字

bucket[h]保存一条链的头指针。计算h，令p=bucket[h]；p存在就比较p.key，不等继续p.next，命中true，走到空false。

```text
桶下标1 → [27] → [14] → [1] → 空
```

箭头表示同义词链的逻辑顺序。一次H只锁定候选链，**不是最终命中证明**，还要比较完整key。

### 3. 拉链法插入与删除

插入先Search防重复，再申请新结点，next指向旧桶头，桶头改成新结点。这里选择课件允许的头插，因此输入1、14、27最终链序倒过来。

删除维护p当前与pre前驱：找到key后，pre存在就让它跳过p；pre为空表示删桶头，直接改bucket[h]。最后delete p。后面的关键字仍由链接保持可达，不需要墓碑标记。

散列函数分布较均匀时，链平均长度约α=n/m；查找平均量级O(1+α)，最坏全部冲突成一条链，为O(n)。拉链法α可以超过1。

### 4. 开放定址：换位置，不另外接链

本程序完整实现讲义的**线性探测**：第i次候选位置为 `(H(key)+i)%m`，i从0到m-1，所有槽位都能依次检查。

课件还列出平方探测、双散列等偏移方案。本教程的可运行插删接口固定线性探测，避免把不同探测序列混用；其他方案需要同时修改查、插、删的探测规则，且未必在任意表长下遍历所有位置。

每个位置分三种状态：EMPTY从未占用、OCCUPIED当前有值、DELETED曾有值但已删除。状态与key分开存，因此不必牺牲某个整数当“空值”。

### 5. 查找为何不能遇到DELETED就停

插入1、14、27依次占下标1、2、3。删除14后若把下标2改成EMPTY，查27就会在2错误停止，漏掉下标3。

```text
下标：  1      2       3
内容： [1]   [已删]   [27]
查27：  ↑  →   ↑   →   ↑命中
```

Search遇OCCUPIED且key相同才命中；遇DELETED继续；遇EMPTY可以判断失败。无EMPTY时必须至多探测m次再返回，不能死循环。

### 6. 插入越过墓碑继续查重

写一个firstDeleted=-1。沿同一探测序列：

1. 遇到相同的已占用key，拒绝重复。
2. 第一次遇DELETED，记住位置，但先不结束。
3. 遇EMPTY说明后面不会再有目标；若记住了墓碑用它，否则用当前空格。
4. 扫完全部m格仍无EMPTY，如果有墓碑仍可重用，没有则表满。

为什么不能一遇墓碑就插？例如上图再次插27，若直接写下标2，原下标3仍有27，就出现重复关键字。记住位置与继续查重是两个同时要完成的任务。

### 7. 删除、装填因子与检查

Erase先Search找到实际槽位，只把状态改成DELETED。内容可以残留，但已不是有效元素。重用时重写key并把状态设OCCUPIED。

开放定址α=n/m不能超过1，接近满时探测可能很长；删除标记积累也会延长探测，工程实现会考虑重建，但本教学版本保持固定表长13。

固定m时最多m次探测；推广m为输入规模，最坏O(m)。均匀散列且装填受控时平均可接近O(1)，不是任意数据、任意满度下保证常数。程序专门检查删除中间冲突项、越过墓碑命中、墓碑后查重、满表以及负key。

## 完整代码与运行入口

独立源码：[16_hash.cpp](../code/16_hash.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <iostream>
#include <random>
#include <set>
const int M = 13;
int H(int key) { return (key % M + M) % M; } // 补充：负关键字也映射到合法地址。
struct HashNode { int key; HashNode *next; };
struct ChainHash { HashNode *bucket[M]{}; };
bool Search(const ChainHash &T, int key) {
    for (auto p = T.bucket[H(key)]; p; p = p->next) if (p->key == key) return true;
    return false;
}
bool Insert(ChainHash &T, int key) {
    if (Search(T, key)) return false;
    int h = H(key); T.bucket[h] = new HashNode{key, T.bucket[h]}; return true;
}
bool Erase(ChainHash &T, int key) {
    int h = H(key); HashNode *p = T.bucket[h], *pre = nullptr;
    while (p && p->key != key) { pre = p; p = p->next; }
    if (!p) return false;
    if (pre) pre->next = p->next;
    else T.bucket[h] = p->next;
    delete p; return true;
}
void Destroy(ChainHash &T) {
    for (auto &p : T.bucket) while (p) { auto q = p; p = p->next; delete q; }
}
enum State { EMPTY, OCCUPIED, DELETED };
struct Cell { int key = 0; State state = EMPTY; };
struct OpenHash { Cell data[M]; };
int Search(const OpenHash &T, int key) {
    for (int i = 0; i < M; ++i) {
        int p = (H(key) + i) % M;
        if (T.data[p].state == EMPTY) return -1;
        if (T.data[p].state == OCCUPIED && T.data[p].key == key) return p;
    }
    return -1;
}
bool Insert(OpenHash &T, int key) {
    int firstDeleted = -1;
    for (int i = 0; i < M; ++i) {
        int p = (H(key) + i) % M;
        if (T.data[p].state == OCCUPIED && T.data[p].key == key) return false;
        if (T.data[p].state == DELETED && firstDeleted == -1) firstDeleted = p;
        if (T.data[p].state == EMPTY) {
            if (firstDeleted != -1) p = firstDeleted;
            T.data[p] = {key, OCCUPIED}; return true;
        }
    }
    if (firstDeleted == -1) return false;
    T.data[firstDeleted] = {key, OCCUPIED}; return true;
}
bool Erase(OpenHash &T, int key) {
    int p = Search(T, key);
    if (p == -1) return false;
    T.data[p].state = DELETED;
    return true;
}
int main() {
    ChainHash C; OpenHash O;
    for (int x : {1, 14, 27}) { assert(Insert(C, x)); assert(Insert(O, x)); }
    assert(Erase(O, 14) && Search(O, 27) >= 0);
    assert(!Insert(O, 27)); // 越过墓碑仍须查重。
    assert(Insert(O, 40));
    std::set<int> ref{1, 27, 40}; std::mt19937 rng(408);
    for (int t = 0; t < 3000; ++t) {
        int x = (int)(rng() % 30) - 15;
        if (rng() % 2) {
            bool expected = !ref.count(x) && ref.size() < M;
            assert(Insert(O, x) == expected); if (expected) ref.insert(x);
        } else assert(Erase(O, x) == (ref.erase(x) != 0));
        for (int k = -15; k < 45; ++k) assert((Search(O, k) >= 0) == (ref.count(k) != 0));
    }
    assert(Search(C, 27) && Erase(C, 1) && Search(C, 14)); Destroy(C);
    std::cout << "hash: OK\n";
}
```
